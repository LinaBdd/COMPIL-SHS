/* grammar.h : PARTIE A - la grammaire SHS (sous-ensemble) en C
 *
 * Ce fichier DECLARE les types et les tableaux. Leur contenu est dans grammar.c.
 * Les autres parties (B, C, D, E) font : #include "grammar.h"
 */
#ifndef GRAMMAR_H
#define GRAMMAR_H

#define PRODUCTION_COUNT 49
#define MAX_MDP_LENGTH 7

/* 1. Non-terminals */
typedef enum {
    program,
    item_list,
    decl,
    suite_var,
    type,
    devtype,
    stmt_list,
    block,
    stmt,
    if_stmt,
    suite_if,
    while_stmt,
    expr,
    suite_rel,
    op_rel,
    expr_add,
    expr_add_reste,
    expr_mul,
    expr_mul_reste,
    primaire,
    NT_COUNT
} NonTerminal;

/* 2. Terminals */
typedef enum {
    KW_HOME,
    ID,
    LBRACE,
    RBRACE,
    KW_VAR,
    COLON,
    KW_DEVICE,
    SEMI,
    ASSIGN,
    KW_INTEGER,
    KW_FLOAT,
    KW_BOOLEAN,
    KW_LIGHT,
    KW_HEATER,
    KW_PRINT,
    LPAREN,
    RPAREN,
    KW_TURN_ON,
    KW_TURN_OFF,
    KW_IF,
    KW_THEN,
    KW_ELSE,
    KW_WHILE,
    EQ,
    NEQ,
    LT,
    GT,
    LE,
    GE,
    PLUS,
    MINUS,
    MUL,
    DIV,
    INT_CST,
    FLOAT_CST,
    KW_TRUE,
    KW_FALSE,
    END_MARKER,  /* # : end of input, added by the parser */
    T_COUNT
} Terminal;

/* 3. Symbol representation */
typedef enum {
    TERMINAL,
    NON_TERMINAL
} SymbolType;

typedef struct {
    SymbolType type;
    int id;
} Symbol;

/* 4. Production representation */
typedef struct {
    NonTerminal left;
    Symbol right[MAX_MDP_LENGTH];
    int length;
} Production;


/* ---- ce que grammar.c fournit aux autres parties ---- */

extern Production productions[PRODUCTION_COUNT];   /* les 49 regles (productions[0] = regle 1) */
extern NonTerminal startSymbol;                    /* l'axiome : program */

extern const char *nt_names[NT_COUNT];             /* nt_names[item_list] = "item_list" */
extern const char *t_names[T_COUNT];               /* t_names[SEMI] = "SEMI", t_names[END_MARKER] = "#" */

void initializeGrammar(void);                      /* remplit productions[] */
int  verifyGrammar(void);                          /* controle la grammaire : 1 si correcte */
const char *symbolName(Symbol s);                  /* nom d'un symbole (terminal ou non-terminal) */
void printGrammar(void);                           /* affiche les 49 regles numerotees */

#endif
