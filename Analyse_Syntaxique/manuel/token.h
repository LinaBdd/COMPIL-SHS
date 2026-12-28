/* token.h : un jeton, tel que le produit l'analyse lexicale (partie D)
 * et tel que le lit la partie E (erreurs). */
#ifndef TOKEN_H
#define TOKEN_H

#include "grammar.h"

/* type d'un jeton hors sous-ensemble (CONST, SENSOR, chaine, '[' ...) :
 * il n'a pas de colonne dans la table M, c'est donc toujours une erreur de syntaxe */
#define AUTRE T_COUNT

typedef struct {
    int  type;       /* un Terminal (KW_HOME, ID, SEMI ... END_MARKER) ou AUTRE */
    int  line;       /* ligne du jeton (a partir de 1) */
    int  col;        /* colonne du jeton (a partir de 1) */
    int  fictif;     /* 1 = jeton cree apres une erreur lexicale (non affiche) */

    char text[24];   /* le texte lu dans le fichier */
} Token;

/* nom d'un type de jeton, pour les affichages */
const char *nom_jeton(int type);

#endif