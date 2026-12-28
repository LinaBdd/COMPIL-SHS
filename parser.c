#include <stdio.h>
#include <stdlib.h>
#include "grammar.h"
#include "first_follow.h"
#include "table_m.h"
#include "parser.h"
#include "errors.h"

#define MAX_PILE 4096
#define RESTE_AFFICHE 8             
int trace_actif = 0;
int corps_atteint = 0;


static int pile[MAX_PILE];
static int sp = 0;                   //le sommet de la pile (le nombre d elements dans la pile)

int  pile_taille(void)  { 
    return sp; 
}

int  pile_sommet(void)  { 
    return pile[sp - 1];
}


void pile_depiler(void) {
    sp--; 
}



void pile_empiler(int s)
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

    for (int i = 0; i < sp; i++) printf("%s ", symbol_name(pile[i]));

    printf("| ");
    for (int i = pos; i < n && i < pos + RESTE_AFFICHE; i++) printf("%s ", term_name[tokens[i].type]);
    if (pos + RESTE_AFFICHE < n) printf("... ");

    printf("| %s\n", action);
}


int analyser(const Token *tokens, int n)
{

    int pos = 0;                     //indice du token courant
    int pas = 0;                     //nombre d'etapes executees par l'analyseur
    int erreurs = 0;
    char action[256];

    sp = 0;
    corps_atteint = 0;
    pile_empiler(T_END);             //le fond de la pile #
    pile_empiler(START);             //l axiome (program)

    if (trace_actif) printf("Pas | Pile (sommet a droite) | Reste | Action\n");

    while (sp > 0) {

        int X = pile_sommet();           // sommet de pile 
        int a = tokens[pos].type;        // jeton courant 
        pas++;

        if (IS_TERM(X)) {

            if (X == a) {
                if (X == T_END) {                                    
                    afficher_trace(pas, tokens, n, pos, "ACCEPTE");
                    pile_depiler();
                    break;
                }

                snprintf(action, sizeof action, "lire %s", term_name[X]);
                afficher_trace(pas, tokens, n, pos, action);

                if (X == T_LBRACE) corps_atteint = 1;
                pile_depiler();
                pos++;
                continue;
            }
        
        } else {
            int p = table_m[NT(X)][a]; 

            if (p != 0) {

                const Production *pr = &grammar[p - 1];
                int k = snprintf(action, sizeof action, "%d: %s ->", p, symbol_name(pr->lhs));

                if (pr->len == 0) snprintf(action + k, sizeof action - k, " (epsilon)"); 
                
                for (int j = 0; j < pr->len; j++)
                    k += snprintf(action + k, sizeof action - k, " %s", symbol_name(pr->rhs[j]));
                afficher_trace(pas, tokens, n, pos, action);

                pile_depiler();
                for (int j = pr->len - 1; j >= 0; j--)               //membre droit a l;envers
                    pile_empiler(pr->rhs[j]);
                continue;
            }
        }

        // erreur terminal different du jeton, ou case vide de la table
        afficher_trace(pas, tokens, n, pos, "ERREUR");
        erreurs++;
        signaler_erreur_syntaxe(tokens[pos].line, tokens[pos].col);

        if (!reprise_erreur(tokens, n, &pos))
            break;                                                   
    }
    return erreurs;
}
