/* parser.c : PARTIE D - analyseur LL(1) a pile (sans recursivite)
 *
 * Principe : la pile contient ce qu'il reste a reconnaitre (# tout au fond, le sommet a droite).
 *   - sommet = terminal  : il doit etre egal au jeton courant -> on le depile et on avance ;
 *   - sommet = non-terminal : on regarde la case TAnalyse[sommet][jeton] -> numero de regle ;
 *                             on depile le non-terminal et on empile la partie droite a l'envers ;
 *   - case vide (-1) ou terminal different : erreur de syntaxe.
 */
#include <stdio.h>
#include <stdlib.h>
#include "grammar.h"
#include "table_m.h"
#include "parser.h"
#include "errors.h"

#define MAX_PILE 4096

#define RESTE_AFFICHE 8

int trace_actif = 0;
int corps_atteint = 0;

static Symbol pile[MAX_PILE];
static int sp = 0;                       /* nombre d'elements dans la pile */

static void empiler(Symbol s)
{
    if (sp >= MAX_PILE) {
        fprintf(stderr, "pile de l'analyseur pleine\n");
        exit(2);
    }
    pile[sp++] = s;
}


static void afficher_trace(int pas, const Token *tokens, int n, int pos, const char *action)
{
    if (!trace_actif) return;

    printf("%3d | ", pas);
    for (int i = 0; i < sp; i++) printf("%s ", symbolName(pile[i]));

    printf("| ");
    for (int i = pos; i < n && i < pos + RESTE_AFFICHE; i++) printf("%s ", nom_jeton(tokens[i].type));
    if (pos + RESTE_AFFICHE < n) printf("... ");

    printf("| %s\n", action);
}

int analyser(const Token *tokens, int n)

{
    int pos = 0;                         /* indice du jeton courant */
    int pas = 0;                         /* numero de l'etape (pour la trace) */
    int erreurs = 0;
    char action[256];

    sp = 0;
    corps_atteint = 0;
    empiler((Symbol){ TERMINAL, END_MARKER });          /* le fond de la pile : # */
    empiler((Symbol){ NON_TERMINAL, startSymbol });     /* l'axiome : program */

    if (trace_actif) printf("Pas | Pile (sommet a droite) | Reste | Action\n");

    while (sp > 0) {
        Symbol X = pile[sp - 1];         /* sommet de la pile */
        int a = tokens[pos].type;        /* jeton courant */

        pas++;

        if (X.type == TERMINAL) {

            if (X.id == a) {
                if (X.id == END_MARKER) {                /* # contre # : c'est fini */
                    afficher_trace(pas, tokens, n, pos, "ACCEPTE");
                    sp--;
                    break;
                }
                snprintf(action, sizeof action, "lire %s", t_names[X.id]);
                afficher_trace(pas, tokens, n, pos, action);

                if (X.id == LBRACE && !corps_atteint) corps_atteint = 1;
                sp--;
                pos++;

                continue;
            }

        } else if (a < T_COUNT) {                        /* AUTRE n'a pas de colonne : erreur */
            int r = TAnalyse[X.id][a];                   /* numero de regle (a partir de 0), -1 = vide */

            if (r != -1) {
                const Production *pr = &productions[r];
                int k = snprintf(action, sizeof action, "%d: %s ->", r + 1, nt_names[pr->left]);

                if (pr->length == 0) snprintf(action + k, sizeof action - k, " (epsilon)");
                for (int j = 0; j < pr->length; j++)
                    k += snprintf(action + k, sizeof action - k, " %s", symbolName(pr->right[j]));
                afficher_trace(pas, tokens, n, pos, action);

                sp--;

                for (int j = pr->length - 1; j >= 0; j--)    /* partie droite a l'envers */
                    empiler(pr->right[j]);
                continue;
            }
        }

        /* erreur : terminal different du jeton, ou case vide de la table */
        afficher_trace(pas, tokens, n, pos, "ERREUR");
        erreurs++;
        signaler_erreur_syntaxe(tokens[pos].line, tokens[pos].col);

        if (!reprise_erreur(tokens, &pos, pile, &sp, corps_atteint))
            break;
    }
    return erreurs;
}