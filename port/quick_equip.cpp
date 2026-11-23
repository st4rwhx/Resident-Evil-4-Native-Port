// -*- coding: utf-8 -*-
// Changer d'arme sans ouvrir la mallette (eventail des favoris de l'appli, 23/11/2026), version native.
//
// En 0.1.9 l'appli rejouait la sequence de la mallette sur le code PowerPC recompile (nj-m1 hle/quick_equip.cpp,
// adresses GameCube). Ici le coeur appelle directement les fonctions du jeu decompile, par leur nom :
//   cItemMgr::search(id) -> cItemMgr::arm(piece) -> WeaponId2WeaponNo/Type -> cPlayer::weaponRelease/Load/Init
// c'est ce que fait la fermeture de la mallette quand l'arme en main change (sscrn : SubScreenExit).
// Regles de refus : pas pendant un tir ni une recharge, seulement quand le jeu laisserait ouvrir la mallette
// (cPlayer::subScrCheck), pas avec Ashley jouable.
// La demande vient de l'appli (NJ_MSG_EQUIP, port/njlink.cpp) ou du Studio (« equiper <id> ») ; elle est executee sur le
// fil du jeu, dans PADRead (port/pad.cpp), entre deux images.
#include <cstdio>

#include "global.h"
#include "item.h"
#include "player.h"
#include "snd.h"

namespace {

int g_req = -1;   // identifiant d'objet demande, -1 = rien

// Rend nullptr si l'arme est (ou vient d'etre mise) en main, sinon la raison du refus.
const char* equip(unsigned id)
{
    GlobalWork* g = pG;
    cPlayer* pl = pPL;
    if (!g || !pl)
        return "pas en jeu";
    if (g->x4FB8 == 1)
        return "Ashley jouable";
    const u8 step = pl->xFE;
    if (step == 4 || step == 2)
        return "tir ou recharge";
    if (!pl->subScrCheck())
        return "le jeu refuse la mallette";
    ItemWork* item = ItemMgr.search((u16) id);
    if (!item)
        return "objet absent";
    if (!ItemMgr.arm(item))
        return "le jeu refuse l'arme";
    const u16 armId = ItemMgr.armId;
    ItemWork* arm = ItemMgr.pArm;
    const u8 no = WeaponId2WeaponNo(armId) & 0xFF;
    const u8 type = WeaponId2WeaponType(armId) & 0xFF;
    const u8 lv = arm ? (u8) (arm->x8 >> 13) : 0;
    if (g->wep_no == no && g->wep_type == type && g->wep_x4FB2 == lv)
        return nullptr;   // deja en main
    SndBlkStop(2);
    pl->weaponRelease();
    pl->weaponLoad(no, type);
    g->wep_x4FB2 = lv;
    pl->weaponInit();
    return nullptr;
}

}  // namespace

extern "C" {

void port_quick_equip_request(int item_id) { __atomic_store_n(&g_req, item_id, __ATOMIC_RELEASE); }

// Fil du jeu, dans PADRead : execute la demande en attente.
void port_quick_equip_run(void)
{
    const int id = __atomic_exchange_n(&g_req, -1, __ATOMIC_ACQ_REL);
    if (id < 0)
        return;
    const char* why = equip((unsigned) id);
    std::printf("[EQUIP] objet %d : %s\n", id, why ? why : "en main");
}

}
