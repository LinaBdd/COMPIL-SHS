#ifndef LEXER_H
#define LEXER_H

#include "grammar.h"
#include "token.h"

/* lit le fichier, renvoie le nombre de jetons (le dernier est END_MARKER), ou -1 si le fichier est introuvable */
int scanner(const char *chemin, Token **tokens);

void afficher_jetons(const Token *tokens, int n);

void afficher_table_symboles(void);

#endif