
#ifndef LEXER_H
#define LEXER_H

#include "grammar.h"

typedef struct {

    int  type;          
    int  line;          
    int  col;           
    int  fictif;        
    char text[24];   

} Token;


int scanner(const char *nom_fichier, Token **tokens);

void afficher_jetons(const Token *tokens, int n);

void afficher_table_symboles(void);

#endif
