/* errors.h : PARTIE E - messages d'erreur et reprise sur erreur
 *
 * Format impose par le sujet :   File "Test", line 4, character 56: syntax error
 */
#ifndef ERRORS_H
#define ERRORS_H

#include "grammar.h"
#include "token.h"

extern const char *nom_fichier;        /* nom affiche dans les messages */
extern int erreurs_lexicales;          /* nombre d'erreurs lexicales signalees */
extern int erreurs_syntaxiques;        /* nombre d'erreurs de syntaxe signalees */

void signaler_erreur_lexicale(int ligne, int col, const char *message);
void signaler_erreur_syntaxe(int ligne, int col);

/* REPRISE EN MODE PANIQUE : appelee par le parseur juste apres signaler_erreur_syntaxe.
 *   tokens, pos   : les jetons et la position du jeton fautif (pos est modifie)
 *   pile, taille  : la pile du parseur (le sommet est pile[*taille - 1]) ; taille est modifie
 *   corps_atteint : 1 si le '{' du programme a deja ete lu, 0 sinon
 * Renvoie 1 si l'analyse peut continuer, 0 si elle doit s'arreter. */
int reprise_erreur(const Token *tokens, int *pos,
                   Symbol *pile, int *taille, int corps_atteint);

#endif
