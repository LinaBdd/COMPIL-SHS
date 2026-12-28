/* errors.c : PARTIE E - messages d'erreur et reprise sur erreur */
#include <stdio.h>
#include "errors.h"

const char *nom_fichier = "Test";
int erreurs_lexicales = 0;
int erreurs_syntaxiques = 0;

/* File "Test", line 4, character 56: lexical error: malformed float */
void signaler_erreur_lexicale(int ligne, int col, const char *message)
{
    erreurs_lexicales++;
    fprintf(stderr, "File \"%s\", line %d, character %d: lexical error: %s\n",
            nom_fichier, ligne, col, message);
}

/* File "Test", line 4, character 56: syntax error */
void signaler_erreur_syntaxe(int ligne, int col)
{
    erreurs_syntaxiques++;
    fprintf(stderr, "File \"%s\", line %d, character %d: syntax error\n",
            nom_fichier, ligne, col);
}

/* vrai si le symbole est une liste d'instructions (item_list ou stmt_list) */
static int est_liste(Symbol s)
{
    return s.type == NON_TERMINAL && (s.id == item_list || s.id == stmt_list);
}

int reprise_erreur(const Token *tokens, int *pos,
                   Symbol *pile, int *taille, int corps_atteint)
{
    if (!corps_atteint) return 0;

    int prof = 0;
    while (tokens[*pos].type != END_MARKER) {
        int t = tokens[*pos].type;
        if (t == LBRACE) prof++;
        else if (t == RBRACE) {
            if (prof == 0) break;
            prof--;
        }
        else if (t == SEMI && prof == 0) { (*pos)++; break; }
        (*pos)++;
    }
    if (tokens[*pos].type == END_MARKER)
        return 0;

    while (*taille > 0 && !est_liste(pile[*taille - 1]))
        (*taille)--;

    return *taille > 0;
}