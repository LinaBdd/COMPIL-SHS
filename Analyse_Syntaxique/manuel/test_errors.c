
#include <stdio.h>
#include "errors.h"

static int echecs = 0;
static void verifier(const char *nom, int ok)
{
    printf("%-45s %s\n", nom, ok ? "OK" : "ECHEC");
    if (!ok) echecs++;
}

int main(void)
{
    /* 1. les messages */
    signaler_erreur_syntaxe(4, 56);
    nom_fichier = "programme.shs";
    signaler_erreur_lexicale(2, 9, "malformed float");
    verifier("compteurs (1 lexicale, 1 syntaxique)",
             erreurs_lexicales == 1 && erreurs_syntaxiques == 1);

    /* 2. reprise : "VAR y INTEGER;" puis une autre instruction.
          pile (bas -> sommet) : # RBRACE item_list suite_var   */
    Symbol pile[10] = { {TERMINAL, END_MARKER}, {TERMINAL, RBRACE},
                        {NON_TERMINAL, item_list}, {NON_TERMINAL, suite_var} };
    int taille = 4;
    Token toks[] = { {KW_INTEGER,1,1}, {SEMI,1,9}, {KW_VAR,2,1},
                     {RBRACE,3,1}, {END_MARKER,3,2} };
    int pos = 0;
    int r = reprise_erreur(toks, &pos, pile, &taille, 1);
    verifier("reprise : continue", r == 1);
    verifier("reprise : ';' consomme (pos = 2)", pos == 2);
    verifier("reprise : sommet = item_list",
             taille == 3 && pile[taille-1].type == NON_TERMINAL && pile[taille-1].id == item_list);

    /* 3. erreur avant le '{' : pas de reprise */
    taille = 4; pos = 0;
    verifier("en-tete HOME : pas de reprise",
             reprise_erreur(toks, &pos, pile, &taille, 0) == 0);

    /* 4. pas de ';' avant la fin du texte : on arrete */
    Token fin[] = { {KW_VAR,5,1}, {ID,5,5}, {END_MARKER,5,6} };
    taille = 4; pos = 0;
    verifier("fin du texte sans ';' : arret",
             reprise_erreur(fin, &pos, pile, &taille, 1) == 0);

    printf("\n%s\n", echecs ? "Des tests ont echoue." : "Tous les tests passent.");
    return echecs ? 1 : 0;
}
