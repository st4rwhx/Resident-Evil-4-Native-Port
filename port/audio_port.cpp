// -*- coding: utf-8 -*-
// Son du coeur natif (phase C du plan, documentation interne).
//
// La bibliotheque AX du SDK (src/lib/AX*.c) est compilee telle quelle : toutes les 5 ms, son rappel d'interruption AI
// (__AXOutAiCallback) prepare une image : il met a jour les blocs de voix, construit une liste de commandes et l'envoie
// au DSP par deux courriers (0xBABE0180 puis l'adresse). Ici :
//   - le « DSP » execute la liste tout de suite avec l'interpreteur AX de Nightjar (runtime/src/hle/ax.cpp, mode memoire
//     native) puis signale la fin de l'image (rappel de reprise) ;
//   - l'« AI » est une sortie OpenSL ES a 32 kHz stereo par tampons de 5 ms. Le fil audio ne fait que compter les
//     tampons consommes ; l'interruption AI est livree dans le fil du jeu, aux points d'interruption (OSDisableInterrupts,
//     comme le GX : port_gx_deliver), parce que les fils du jeu se passent un jeton et qu'aucun code du jeu ne doit
//     tourner sur le fil audio.
#ifndef __APPLE__
#include <SLES/OpenSLES.h>
#include <SLES/OpenSLES_Android.h>
#endif

#include <atomic>
#include <cstdio>
#include <cstring>
#include <cstdlib>

#include <dolphin.h>
#include <dolphin/dsp.h>
#include <dolphin/ai.h>

namespace nj::runtime::hle {
void ax_hle_command_list(uint32_t list_addr, uint32_t size_words);   // runtime/src/hle/ax.cpp
void ax_hle_set_native(const uint8_t* aram, uint32_t aram_size);
#if PORT_P64
void ax_hle_set_base(uintptr_t base);   // N7 : base de la fenetre de 4 Go (adresses du jeu = decalages)
void ax_hle_set_img_base(uintptr_t base);   // iOS : base des adresses < 0x80000000 (donnees statiques)
#endif
}
extern "C" void* port_aram_host(u32 addr, u32 length);   // port/aram.cpp
extern "C" u32 __AXGetNumVoices(void);
extern "C" u32 port_ax_acq_calls, port_ax_acq_ok, port_ax_state_on;   // src/lib/AXAlloc.c
extern "C" void port_snd_str_debug(void);
extern "C" int port_host_scope;   // port/arm_hooks.cpp
extern "C" void port_snd_flags_debug(void);
extern "C" void port_evt_debug(void);
extern "C" void port_dc_debug(void);
extern "C" void port_block_debug(void);   // src/game/block.cpp   // src/game/datactrl.cpp   // src/game/event.cpp   // src/game/snd.cpp   // src/game/snd_str0.cpp
extern "C" u32 Snd_ctrl_work[];   // src/game/snd_ram.cpp (SND_CTRL_WORK : image a 0x00, dernier son a 0x08)                    // src/lib/AXVPB.c

namespace {

// ------------------------------------------------------------------ sortie OpenSL ES
const int kFrames = 160;                 // 5 ms a 32 kHz
const int kRing = 16;                    // tampons d'avance (80 ms)
short g_ring[kRing][kFrames * 2];        // L, R entrelaces
std::atomic<unsigned> g_ring_w{0}, g_ring_r{0};
std::atomic<unsigned> g_ai_ticks{0};     // tampons consommes par la sortie, pas encore livres au jeu
std::atomic<unsigned> g_underruns{0};    // tampons de silence servis faute de son pret (diagnostic)
short g_silence[kFrames * 2];

#ifdef __APPLE__
// iOS (18/11, I4) : pas d'OpenSL ES. Le moteur Nightjar, dans le meme processus, tire les tampons de l'anneau depuis son
// rappel audio (nj_core_audio_pull, plus bas) : meme logique que sl_callback (silence si le jeu est en retard, un tic
// AI par tampon de 5 ms consomme).
bool g_sl_ok;
bool sl_start()
{
    if (!g_sl_ok)
        std::printf("[AUDIO] sortie par le moteur (meme processus) : 32 kHz stereo, tampons de 5 ms\n");
    g_sl_ok = true;
    return true;
}
#else
SLObjectItf g_engine_obj, g_mix_obj, g_player_obj;
SLEngineItf g_engine;
SLPlayItf g_play;
SLAndroidSimpleBufferQueueItf g_queue;
bool g_sl_ok;

void sl_callback(SLAndroidSimpleBufferQueueItf q, void*)
{
    const unsigned r = g_ring_r.load(std::memory_order_relaxed);
    if (r != g_ring_w.load(std::memory_order_acquire)) {
        (*q)->Enqueue(q, g_ring[r % kRing], sizeof g_ring[0]);
        g_ring_r.store(r + 1, std::memory_order_release);
    } else {
        (*q)->Enqueue(q, g_silence, sizeof g_silence);   // le jeu est en retard : silence plutot qu'un trou
    }
    g_ai_ticks.fetch_add(1, std::memory_order_release);
}

bool sl_start()
{
    if (g_sl_ok)
        return true;
    if (slCreateEngine(&g_engine_obj, 0, nullptr, 0, nullptr, nullptr) != SL_RESULT_SUCCESS)
        return false;
    (*g_engine_obj)->Realize(g_engine_obj, SL_BOOLEAN_FALSE);
    (*g_engine_obj)->GetInterface(g_engine_obj, SL_IID_ENGINE, &g_engine);
    (*g_engine)->CreateOutputMix(g_engine, &g_mix_obj, 0, nullptr, nullptr);
    (*g_mix_obj)->Realize(g_mix_obj, SL_BOOLEAN_FALSE);
    SLDataLocator_AndroidSimpleBufferQueue loc = {SL_DATALOCATOR_ANDROIDSIMPLEBUFFERQUEUE, 4};
    SLDataFormat_PCM fmt = {SL_DATAFORMAT_PCM, 2, SL_SAMPLINGRATE_32, SL_PCMSAMPLEFORMAT_FIXED_16,
                            SL_PCMSAMPLEFORMAT_FIXED_16, SL_SPEAKER_FRONT_LEFT | SL_SPEAKER_FRONT_RIGHT,
                            SL_BYTEORDER_LITTLEENDIAN};
    SLDataSource src = {&loc, &fmt};
    SLDataLocator_OutputMix out = {SL_DATALOCATOR_OUTPUTMIX, g_mix_obj};
    SLDataSink sink = {&out, nullptr};
    const SLInterfaceID ids[1] = {SL_IID_ANDROIDSIMPLEBUFFERQUEUE};
    const SLboolean req[1] = {SL_BOOLEAN_TRUE};
    if ((*g_engine)->CreateAudioPlayer(g_engine, &g_player_obj, &src, &sink, 1, ids, req) != SL_RESULT_SUCCESS)
        return false;
    (*g_player_obj)->Realize(g_player_obj, SL_BOOLEAN_FALSE);
    (*g_player_obj)->GetInterface(g_player_obj, SL_IID_PLAY, &g_play);
    (*g_player_obj)->GetInterface(g_player_obj, SL_IID_ANDROIDSIMPLEBUFFERQUEUE, &g_queue);
    (*g_queue)->RegisterCallback(g_queue, sl_callback, nullptr);
    for (int i = 0; i < 4; ++i)   // amorce : 20 ms de silence, puis le rappel enchaine
        (*g_queue)->Enqueue(g_queue, g_silence, sizeof g_silence);
    (*g_play)->SetPlayState(g_play, SL_PLAYSTATE_PLAYING);
    g_sl_ok = true;
    std::printf("[AUDIO] sortie OpenSL ES : 32 kHz stereo, tampons de 5 ms\n");
    return true;
}
#endif

// ------------------------------------------------------------------ AI
AIDCallback g_ai_cb;
const short* g_ai_buf;      // tampon de sortie courant (ecrit par le DSP : paires R, L de s16 natifs)
u32 g_ai_len;
bool g_ai_running;

// ------------------------------------------------------------------ DSP
DSPTaskInfo* g_task;
int g_mail_state;           // 0 attente, 1 adresse de liste attendue
u32 g_list_words;
bool g_resume_pending;      // la liste a ete mixee : le DSP « rend la main » (rappel de reprise) apres la livraison
bool g_delivering;
unsigned g_mixed;           // listes de commandes executees

void push_current_buffer()
{
    const unsigned w = g_ring_w.load(std::memory_order_relaxed);
    if (w - g_ring_r.load(std::memory_order_acquire) >= (unsigned) kRing)
        return;                                    // la sortie est pleine : on garde l'avance qu'on a
    short* d = g_ring[w % kRing];
    if (g_ai_buf && g_ai_len >= (u32) (kFrames * 4)) {
        for (int i = 0; i < kFrames; ++i) {        // R, L -> L, R
            d[2 * i] = g_ai_buf[2 * i + 1];
            d[2 * i + 1] = g_ai_buf[2 * i];
        }
    } else {
        std::memset(d, 0, sizeof g_ring[0]);
    }
    g_ring_w.store(w + 1, std::memory_order_release);
    // NJ_AUDIODUMP=1 : les 30 premieres secondes de sortie dans audio_dump.raw (s16 L,R a 32 kHz), pour l'analyse
    static FILE* dump = std::getenv("NJ_AUDIODUMP") ? std::fopen("audio_dump.raw", "wb") : nullptr;
    static int dumped;
    if (dump) {
        std::fwrite(d, sizeof g_ring[0], 1, dump);
        if (++dumped >= 6000) {
            std::fclose(dump);
            dump = nullptr;
            std::printf("[AUDIO] audio_dump.raw ecrit (30 s)\n");
        }
    }
    // mesure sans ecouter : pic du signal et images mixees, toutes les 10 s
    static int peak, frames, mixed_seen;
    for (int i = 0; i < kFrames * 2; ++i) {
        const int a = d[i] < 0 ? -d[i] : d[i];
        if (a > peak)
            peak = a;
    }
    if (++frames >= 2000) {
        std::printf("[AUDIO] 10 s : pic %d, voix AX %u (acquises %u/%u, lancees %u), pilote images %u req %u, images mixees %u, retard sortie %u, sous-alimentation %u\n", peak, (unsigned) __AXGetNumVoices(), (unsigned) port_ax_acq_ok, (unsigned) port_ax_acq_calls, (unsigned) port_ax_state_on, (unsigned) Snd_ctrl_work[0], (unsigned) Snd_ctrl_work[2], g_mixed - mixed_seen,
                    g_ring_w.load() - g_ring_r.load(), g_underruns.exchange(0));
        mixed_seen = g_mixed;
        port_snd_str_debug();
        port_snd_flags_debug();
        port_evt_debug();
        port_dc_debug();
        port_block_debug();
        peak = 0;
        frames = 0;
    }
}

}  // namespace

extern "C" {

// Livree depuis OSDisableInterrupts (port/os.cpp) : les tampons consommes par la sortie deviennent des interruptions AI
// du jeu ; apres chaque image mixee, le rappel de reprise du DSP.
void port_audio_deliver(void)
{
    if (g_delivering || !g_ai_running)
        return;
    unsigned n = g_ai_ticks.exchange(0, std::memory_order_acq_rel);
    if (n == 0)
        return;
    // iOS (23/11) : le moteur tire 1024 images d'un coup (6,4 tampons de 5 ms) ; le plafond de 4 jetait 2 a 3 tampons sur 6 :
    // un tiers de silence, d'ou le son « horrible ». Sous Android la sortie rend les tampons un par un.
#ifdef __APPLE__
    const unsigned kMaxTicks = 16;
#else
    const unsigned kMaxTicks = 4;
#endif
    if (n > kMaxTicks)
        n = kMaxTicks;                                    // le jeu a pris du retard : ne pas rattraper en rafale
    g_delivering = true;
    for (unsigned k = 0; k < n; ++k) {
        push_current_buffer();
        if (g_ai_cb)
            g_ai_cb();
        if (g_resume_pending && g_task) {
            g_resume_pending = false;
            if (g_task->res_cb)
                g_task->res_cb(g_task);
        }
    }
    g_delivering = false;
}

// --- AI
void AIInit(u8* stack) { (void) stack; }
void AIReset(void) {}
AIDCallback AIRegisterDMACallback(AIDCallback callback)
{
    AIDCallback old = g_ai_cb;
    g_ai_cb = callback;
    return old;
}
void AIInitDMA(u32 start_addr, u32 length)
{
    g_ai_buf = (const short*) port_ptr64(start_addr);   // N7 : base | adresse GC
    g_ai_len = length;
}
void AIStartDMA(void)
{
    static bool aram_set = false;
    if (!aram_set) {
        aram_set = true;
        nj::runtime::hle::ax_hle_set_native((const uint8_t*) port_aram_host(0, 0x1000000u), 0x1000000u);
#if PORT_P64
        nj::runtime::hle::ax_hle_set_base(g_port_base);
#if defined(__APPLE__)
        nj::runtime::hle::ax_hle_set_img_base(g_port_img);   // ptr32.h : deux bases sur iOS
#endif
#endif
    }
    g_ai_running = sl_start();
}
void AIStopDMA(void) { g_ai_running = false; }
void AISetStreamVolLeft(u8 vol) { (void) vol; }
void AISetStreamVolRight(u8 vol) { (void) vol; }

// --- DSP
void DSPInit(void) {}
BOOL DSPCheckInit(void) { return TRUE; }
u32 DSPCheckMailToDSP(void) { return 0; }      // la boite est vide : le courrier a ete lu aussitot
DSPTaskInfo* DSPAddTask(DSPTaskInfo* task)
{
    g_task = task;
    if (task && task->init_cb)
        task->init_cb(task);                      // le microcode est « demarre » tout de suite
    return task;
}
DSPTaskInfo* DSPAssertTask(DSPTaskInfo* task)
{
    g_resume_pending = true;                      // le DSP rend la main a la prochaine livraison
    return task;
}
DSPTaskInfo* DSPCancelTask(DSPTaskInfo* task)
{
    if (task && task->done_cb)
        task->done_cb(task);
    if (task == g_task)
        g_task = nullptr;
    return task;
}
void DSPSendMailToDSP(u32 mail)
{
    if (g_mail_state == 1) {                      // l'adresse de la liste de commandes : on mixe l'image
        // Le mixeur (runtime Nightjar, C++) tourne sur le fil du jeu : ses allocations ne doivent pas aller dans le tas du
        // jeu (15/11 : tas plein -> operator new(0) rendait 0 -> plantage dans le mixeur, r100 apres 10 400 images).
        ++port_host_scope;
        nj::runtime::hle::ax_hle_command_list(mail, g_list_words);
        --port_host_scope;
        ++g_mixed;
        g_mail_state = 0;
        g_resume_pending = true;
        return;
    }
    if ((mail >> 16) == 0xBABEu) {
        g_list_words = mail & 0xFFFFu;
        g_mail_state = 1;
    }
}

}  // extern "C"

// Mode son de l'IPL (reglage de la console) : stereo, comme une GameCube reglee par defaut ; le jeu le relit au
// demarrage (Snd_sound_mode_init) et l'option du menu le change ensuite.
extern "C" {
static u32 g_sound_mode = 1;   // OS_SOUND_MODE_STEREO
u32 OSGetSoundMode(void) { return g_sound_mode; }
void OSSetSoundMode(u32 mode) { g_sound_mode = mode ? 1u : 0u; }
}

#ifdef __APPLE__
// Rappel audio du moteur (iOS) : `frames` images stereo s16 a 32 kHz dans `out` (L, R entrelaces).
extern "C" int nj_core_audio_pull(short* out, int frames)
{
    static int pos = 0;   // position dans le tampon de l'anneau en cours de lecture
    int done = 0;
    while (done < frames) {
        const unsigned r = g_ring_r.load(std::memory_order_relaxed);
        const bool have = r != g_ring_w.load(std::memory_order_acquire);
        if (!have && pos == 0)
            g_underruns.fetch_add(1, std::memory_order_relaxed);
        const short* src = have ? g_ring[r % kRing] : g_silence;
        const int n = (frames - done) < (kFrames - pos) ? (frames - done) : (kFrames - pos);
        std::memcpy(out + 2 * done, src + 2 * pos, (size_t) n * 2 * sizeof(short));
        done += n;
        pos += n;
        if (pos >= kFrames) {
            pos = 0;
            if (have)
                g_ring_r.store(r + 1, std::memory_order_release);
            g_ai_ticks.fetch_add(1, std::memory_order_release);
        }
    }
    return frames;
}
#endif
