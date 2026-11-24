#!/bin/bash
# Controles statiques des familles de bogues du portage, a lancer avant chaque nightly (famille 13 h : pointeur dans un int).
#   port/outils/audit_tout.sh [racine du depot]        PYTHON=<interpreteur> pour choisir Python (defaut : python)
# Chaque controle compare son resultat a la base de reference (celle du 24/11/2026) : tout NOUVEAU cas fait echouer le script.
# Une base qui baisse n'est pas une erreur ; la mettre a jour ici. Sortie : 0 = rien de nouveau, 1 = a examiner.
R="${1:-.}"
PY="${PYTHON:-python}"
cd "$R" || exit 2
FAIL=0
check() {   # nom  valeur_mesuree  base
    if [ "$2" -gt "$3" ]; then echo "ECHEC  $1 : $2 (base $3)"; FAIL=1; else echo "ok     $1 : $2 (base $3)"; fi
}

# 1. (T*) (i * sizeof(X) + (u32) p) : la base de la fenetre est perdue (p64_sizeof.py)
n=$("$PY" -I port/outils/p64_sizeof.py 2>&1 | sed -n 's/^total //p' | tail -1); check "p64_sizeof (entier 32 bits -> pointeur par sizeof)" "${n:-999}" 0

# 2. calques u8 pad[0xNN] avec pointeurs bruts (calques_64.py)
n=$("$PY" -I port/outils/calques_64.py 2>&1 | sed -n 's/.*dont avec pointeurs bruts \([0-9]*\).*/\1/p' | tail -1); check "calques avec pointeurs bruts" "${n:-999}" 0

# 3. declarations locales contre definitions (audit_prototypes.py) : 7 faux positifs connus (math, db_widget, setCoord)
n=$("$PY" -I port/outils/audit_prototypes.py . 2>&1 | sed -n 's/^\([0-9]*\) declaration(s) en desaccord.*/\1/p' | tail -1); check "prototypes en desaccord" "${n:-999}" 7

# 4. structures par valeur / par adresse (abi_scan.py) : 7 connus
n=$("$PY" -I port/outils/abi_scan.py . 2>&1 | sed -n 's/^\([0-9]*\) divergences.*/\1/p' | tail -1); check "abi_scan (Vec par valeur / adresse)" "${n:-999}" 7

# 5. alias asm() dangereux autres que LONGUEUR / INCONNU (audit_alias_abi.py) : ordre ou classe de parametre change
n=$("$PY" -I port/outils/audit_alias_abi.py . 2>&1 | grep -cE '^(ORDRE|CLASSE|DANGER)'); check "alias asm() dangereux" "$n" 0

# 6. appel direct d'un rappel typé (int) sans decodage 64 bits : le motif qui a donne les 3 bogues du 24/11
#    (SceExec(0), sceAtFunc_exec, SceExecItemEvent). Toute ligne de ce motif doit etre dans un #if PORT_P64 ... #else.
n=$(grep -rnE '\(\(void \(\*\)\(int\)\) *[A-Za-z_>.-]+\)\(' src port --include=*.cpp 2>/dev/null | grep -vE 'port_ptr64|\(void \(\*\)\(void\*\)\)' | wc -l)
check "appels directs de rappels (int) : lignes du motif (sce_at et sce_sys, apres le #else)" "$n" 2

[ "$FAIL" = 0 ] && echo "audit_tout : rien de nouveau" || echo "audit_tout : A EXAMINER"
exit $FAIL
