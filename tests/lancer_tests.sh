#!/bin/sh
# Lance les tests sur les deux chaines et compare.
#   tests/sous_ensemble/    : Bison ET analyseur manuel (resultats compares)
#   tests/langage_complet/  : Bison seulement
# Convention : un fichier "valide_*.shs" doit etre accepte, "err_*.shs" doit etre refuse.
# Utilisation : "make test" a la racine du projet (ou : sh tests/lancer_tests.sh)

RACINE=$(cd "$(dirname "$0")/.." && pwd)
BISON="$RACINE/Analyse_syntaxique/automatique/shs"
MANUEL="$RACINE/Analyse_syntaxique/manuel/analyseur"
OK=0; KO=0

verifier() {  # $1 = description, $2 = 0 si OK
    if [ "$2" = 0 ]; then OK=$((OK+1)); printf "  OK     %s\n" "$1"
    else KO=$((KO+1)); printf "  ECHEC  %s\n" "$1"; fi
}
attendu() {   # code de sortie attendu d'apres le nom du fichier
    case "$(basename "$1")" in valide_*) echo 0 ;; *) echo 1 ;; esac
}
erreurs() {   # les lignes "File ..." affichees sur la sortie d'erreur
    "$1" "$2" 2>&1 >/dev/null | grep '^File' | head -1
}

echo "== sous_ensemble : Bison et analyseur manuel =="
for f in "$RACINE"/tests/sous_ensemble/*.shs; do
    nom=$(basename "$f"); att=$(attendu "$f")
    "$BISON" "$f" >/dev/null 2>&1;  b=$?
    "$MANUEL" "$f" >/dev/null 2>&1; m=$?
    [ "$b" = "$att" ] && [ "$m" = "$att" ]; r=$?
    verifier "$nom : verdict (attendu $att, Bison $b, manuel $m)" $r
    if [ "$att" = 1 ]; then
        [ "$(erreurs "$BISON" "$f")" = "$(erreurs "$MANUEL" "$f")" ]; r=$?
        verifier "$nom : memes lignes d'erreur" $r
    fi
done

echo "== langage_complet : Bison seulement =="
for f in "$RACINE"/tests/langage_complet/*.shs; do
    nom=$(basename "$f"); att=$(attendu "$f")
    "$BISON" "$f" >/dev/null 2>&1; b=$?
    [ "$b" = "$att" ]; r=$?
    verifier "$nom : verdict (attendu $att, Bison $b)" $r
done

echo
echo "$OK reussi(s), $KO echec(s)"
[ "$KO" = 0 ]
