#ifndef PARSER_H
#define PARSER_H

#include "token.h"

extern int trace_actif;       /* 1 = afficher Pile / Reste / Action a chaque pas */
extern int corps_atteint;     /* 1 = le '{' du programme a ete lu (sert a la reprise sur erreur) */

/* analyse les n jetons ; renvoie le nombre d'erreurs de syntaxe signalees */
int analyser(const Token *tokens, int n);

#endif