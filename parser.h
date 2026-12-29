#ifndef PARSER_H
#define PARSER_H

#include "lexer.h"

extern int trace_actif;       //si elle est a  1 = afficher Pile / Reste / Action a chaque pas */
extern int corps_atteint;     // si elle est a 1 = l'accolade ouvrante du programme a ete lue (sert a la reprise) 

//l'analyse les n jetons  renvoie le nombre d'erreurs de syntaxe signalees 
int analyser(const Token *tokens, int n);


int  pile_taille(void);
int  pile_sommet(void);
void pile_depiler(void);
void pile_empiler(int symbole);

#endif
