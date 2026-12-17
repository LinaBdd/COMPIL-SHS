
#include <stdio.h>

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


/* 5. Grammar storage */
Production productions[PRODUCTION_COUNT];

NonTerminal startSymbol = program;/*axiome de debut*/


/* 6. Initialize the grammar */
void initializeGrammar(void)
{
    /*we choosed this representation instead of intializing each field alone like productions[0].left = program;
          productions[0].right[0].type = TERMINAL;
          productions[0].right[0].id = KW_HOME; that's too much :')*/

    /* Production 1:
       program -> KW_HOME ID LBRACE item_list RBRACE */
    productions[0] = (Production) { 
        program,
        {
            {TERMINAL, KW_HOME},
            {TERMINAL, ID},
            {TERMINAL, LBRACE},
            {NON_TERMINAL, item_list},
            {TERMINAL, RBRACE}
        },
        5
    };

    /* Production 2:
       item_list -> decl item_list */
    productions[1] = (Production) {
        item_list,
        {
            {NON_TERMINAL, decl},
            {NON_TERMINAL, item_list}
        },
        2
    };

    /* Production 3:
       item_list -> stmt item_list */
    productions[2] = (Production) {
        item_list,
        {
            {NON_TERMINAL, stmt},
            {NON_TERMINAL, item_list}
        },
        2
    };

    /* Production 4:
       item_list -> epsilon */
    productions[3] = (Production) {
        item_list, {}, 0
    };

    /* Production 5:
       decl -> KW_VAR ID COLON type suite_var */
    productions[4] = (Production) {
        decl,
        {
            {TERMINAL, KW_VAR},
            {TERMINAL, ID},
            {TERMINAL, COLON},
            {NON_TERMINAL, type},
            {NON_TERMINAL, suite_var}
        },
        5
    };

    /* Production 6:
       decl -> KW_DEVICE ID COLON devtype SEMI */
    productions[5] = (Production) {
        decl,
        {
            {TERMINAL, KW_DEVICE},
            {TERMINAL, ID},
            {TERMINAL, COLON},
            {NON_TERMINAL, devtype},
            {TERMINAL, SEMI}
        },
        5
    };

    /* Production 7:
       suite_var -> SEMI */
    productions[6] = (Production) {
        suite_var,
        {
            {TERMINAL, SEMI}
        },
        1
    };

    /* Production 8:
       suite_var -> ASSIGN expr SEMI */
    productions[7] = (Production) {
        suite_var,
        {
            {TERMINAL, ASSIGN},
            {NON_TERMINAL, expr},
            {TERMINAL, SEMI}
        },
        3
    };

    /* Production 9:
       type -> KW_INTEGER */
    productions[8] = (Production) {
        type,
        {
            {TERMINAL, KW_INTEGER}
        },
        1
    };

    /* Production 10:
       type -> KW_FLOAT */
    productions[9] = (Production) {
        type,
        {
            {TERMINAL, KW_FLOAT}
        },
        1
    };

    /* Production 11:
       type -> KW_BOOLEAN */
    productions[10] = (Production) {
        type,
        {
            {TERMINAL, KW_BOOLEAN}
        },
        1
    };

    /* Production 12:
       devtype -> KW_LIGHT */
    productions[11] = (Production) {
        devtype,
        {
            {TERMINAL, KW_LIGHT}
        },
        1
    };

    /* Production 13:
       devtype -> KW_HEATER */
    productions[12] = (Production) {
        devtype,
        {
            {TERMINAL, KW_HEATER}
        },
        1
    };

    /* Production 14:
       stmt_list -> stmt stmt_list */
    productions[13] = (Production) {
        stmt_list,
        {
            {NON_TERMINAL, stmt},
            {NON_TERMINAL, stmt_list}
        },
        2
    };

    /* Production 15:
       stmt_list -> epsilon */
    productions[14] = (Production) {
        stmt_list, {}, 0
    };

    /* Production 16:
       block -> LBRACE stmt_list RBRACE */
    productions[15] = (Production) {
        block,
        {
            {TERMINAL, LBRACE},
            {NON_TERMINAL, stmt_list},
            {TERMINAL, RBRACE}
        },
        3
    };

    /* Production 17:
       stmt -> ID ASSIGN expr SEMI */
    productions[16] = (Production) {
        stmt,
        {
            {TERMINAL, ID},
            {TERMINAL, ASSIGN},
            {NON_TERMINAL, expr},
            {TERMINAL, SEMI}
        },
        4
    };

    /* Production 18:
       stmt -> KW_PRINT LPAREN expr RPAREN SEMI */
    productions[17] = (Production) {
        stmt,
        {
            {TERMINAL, KW_PRINT},
            {TERMINAL, LPAREN},
            {NON_TERMINAL, expr},
            {TERMINAL, RPAREN},
            {TERMINAL, SEMI}
        },
        5
    };

    /* Production 19:
       stmt -> KW_TURN_ON LPAREN ID RPAREN SEMI */
    productions[18] = (Production) {
        stmt,
        {
            {TERMINAL, KW_TURN_ON},
            {TERMINAL, LPAREN},
            {TERMINAL, ID},
            {TERMINAL, RPAREN},
            {TERMINAL, SEMI}
        },
        5
    };

    /* Production 20:
       stmt -> KW_TURN_OFF LPAREN ID RPAREN SEMI */
    productions[19] = (Production) {
        stmt,
        {
            {TERMINAL, KW_TURN_OFF},
            {TERMINAL, LPAREN},
            {TERMINAL, ID},
            {TERMINAL, RPAREN},
            {TERMINAL, SEMI}
        },
        5
    };

    /* Production 21:
       stmt -> if_stmt */
    productions[20] = (Production) {
        stmt,
        {
            {NON_TERMINAL, if_stmt}
        },
        1
    };

    /* Production 22:
       stmt -> while_stmt */
    productions[21] = (Production) {
        stmt,
        {
            {NON_TERMINAL, while_stmt}
        },
        1
    };

    /* Production 23:
       if_stmt -> KW_IF LPAREN expr RPAREN KW_THEN block suite_if */
    productions[22] = (Production) {
        if_stmt,
        {
            {TERMINAL, KW_IF},
            {TERMINAL, LPAREN},
            {NON_TERMINAL, expr},
            {TERMINAL, RPAREN},
            {TERMINAL, KW_THEN},
            {NON_TERMINAL, block},
            {NON_TERMINAL, suite_if}
        },
        7
    };

    /* Production 24:
       suite_if -> KW_ELSE block */
    productions[23] = (Production) {
        suite_if,
        {
            {TERMINAL, KW_ELSE},
            {NON_TERMINAL, block}
        },
        2
    };

    /* Production 25:
       suite_if -> epsilon */
    productions[24] = (Production) {
        suite_if, {}, 0
    };

    /* Production 26:
       while_stmt -> KW_WHILE LPAREN expr RPAREN block */
    productions[25] = (Production) {
        while_stmt,
        {
            {TERMINAL, KW_WHILE},
            {TERMINAL, LPAREN},
            {NON_TERMINAL, expr},
            {TERMINAL, RPAREN},
            {NON_TERMINAL, block}
        },
        5
    };

    /* Production 27:
       expr -> expr_add suite_rel */
    productions[26] = (Production) {
        expr,
        {
            {NON_TERMINAL, expr_add},
            {NON_TERMINAL, suite_rel}
        },
        2
    };

    /* Production 28:
       suite_rel -> op_rel expr_add */
    productions[27] = (Production) {
        suite_rel,
        {
            {NON_TERMINAL, op_rel},
            {NON_TERMINAL, expr_add}
        },
        2
    };

    /* Production 29:
       suite_rel -> epsilon */
    productions[28] = (Production) {
        suite_rel, {}, 0
    };

    /* Productions 30-35:
       op_rel -> EQ | NEQ | LT | GT | LE | GE */

    productions[29] = (Production) {
        op_rel, {{TERMINAL, EQ}}, 1
    };

    productions[30] = (Production) {
        op_rel, {{TERMINAL, NEQ}}, 1
    };

    productions[31] = (Production) {
        op_rel, {{TERMINAL, LT}}, 1
    };

    productions[32] = (Production) {
        op_rel, {{TERMINAL, GT}}, 1
    };

    productions[33] = (Production) {
        op_rel, {{TERMINAL, LE}}, 1
    };

    productions[34] = (Production) {
        op_rel, {{TERMINAL, GE}}, 1
    };

    /* Production 36:
       expr_add -> expr_mul expr_add_reste */
    productions[35] = (Production) {
        expr_add,
        {
            {NON_TERMINAL, expr_mul},
            {NON_TERMINAL, expr_add_reste}
        },
        2
    };

    /* Production 37:
       expr_add_reste -> PLUS expr_mul expr_add_reste */
    productions[36] = (Production) {
        expr_add_reste,
        {
            {TERMINAL, PLUS},
            {NON_TERMINAL, expr_mul},
            {NON_TERMINAL, expr_add_reste}
        },
        3
    };

    /* Production 38:
       expr_add_reste -> MINUS expr_mul expr_add_reste */
    productions[37] = (Production) {
        expr_add_reste,
        {
            {TERMINAL, MINUS},
            {NON_TERMINAL, expr_mul},
            {NON_TERMINAL, expr_add_reste}
        },
        3
    };

    /* Production 39:
       expr_add_reste -> epsilon */
    productions[38] = (Production) {
        expr_add_reste, {}, 0
    };

    /* Production 40:
       expr_mul -> primaire expr_mul_reste */
    productions[39] = (Production) {
        expr_mul,
        {
            {NON_TERMINAL, primaire},
            {NON_TERMINAL, expr_mul_reste}
        },
        2
    };

    /* Production 41:
       expr_mul_reste -> MUL primaire expr_mul_reste */
    productions[40] = (Production) {
        expr_mul_reste,
        {
            {TERMINAL, MUL},
            {NON_TERMINAL, primaire},
            {NON_TERMINAL, expr_mul_reste}
        },
        3
    };

    /* Production 42:
       expr_mul_reste -> DIV primaire expr_mul_reste */
    productions[41] = (Production) {
        expr_mul_reste,
        {
            {TERMINAL, DIV},
            {NON_TERMINAL, primaire},
            {NON_TERMINAL, expr_mul_reste}
        },
        3
    };

    /* Production 43:
       expr_mul_reste -> epsilon */
    productions[42] = (Production) {
        expr_mul_reste, {}, 0
    };

    /* Production 44:
       primaire -> INT_CST */
    productions[43] = (Production) {
        primaire,
        {
            {TERMINAL, INT_CST}
        },
        1
    };

    /* Production 45:
       primaire -> FLOAT_CST */
    productions[44] = (Production) {
        primaire,
        {
            {TERMINAL, FLOAT_CST}
        },
        1
    };

    /* Production 46:
       primaire -> KW_TRUE */
    productions[45] = (Production) {
        primaire,
        {
            {TERMINAL, KW_TRUE}
        },
        1
    };

    /* Production 47:
       primaire -> KW_FALSE */
    productions[46] = (Production) {
        primaire,
        {
            {TERMINAL, KW_FALSE}
        },
        1
    };

    /* Production 48:
       primaire -> ID */
    productions[47] = (Production) {
        primaire,
        {
            {TERMINAL, ID}
        },
        1
    };

    /* Production 49:
       primaire -> LPAREN expr RPAREN */
    productions[48] = (Production) {
        primaire,
        {
            {TERMINAL, LPAREN},
            {NON_TERMINAL, expr},
            {TERMINAL, RPAREN}
        },
        3
    };
}


int verifyGrammar(void)
{
    int errors = 0;
    int epsilonCount = 0;
    int maxLength = 0;

    int i, j;

    for (i = 0; i < PRODUCTION_COUNT; i++)
    {
       
        if (productions[i].left < 0 ||
            productions[i].left >= NT_COUNT)
        {
            printf("Error in production %d: invalid left side.\n", i + 1);
            errors++;
            continue;
        }

        
        if (productions[i].length < 0 ||
            productions[i].length > MAX_MDP_LENGTH)
        {
            printf("Error in production %d: invalid length.\n", i + 1);
            errors++;
            continue;
        }

        if (productions[i].length == 0)
        {
            epsilonCount++;
        }

        if (productions[i].length > maxLength)
        {
            maxLength = productions[i].length;
        }

        for (j = 0; j < productions[i].length; j++)
        {
            if (productions[i].right[j].type == TERMINAL)
            {
                if (productions[i].right[j].id < 0 ||
                    productions[i].right[j].id >= T_COUNT)
                {
                    printf("Error in production %d: invalid terminal.\n", i + 1);
                    errors++;
                }
            }
            else if (productions[i].right[j].type == NON_TERMINAL)
            {
                if (productions[i].right[j].id < 0 ||
                    productions[i].right[j].id >= NT_COUNT)
                {
                    printf("Error in production %d: invalid non-terminal.\n", i + 1);
                    errors++;
                }
            }
            else
            {
                printf("Error in production %d: invalid symbol type.\n", i + 1);
                errors++;
            }
        }
    }

    if (epsilonCount != 6)
    {
        printf("Error: expected 6 epsilon productions, found %d.\n",
               epsilonCount);
        errors++;
    }

    if (errors == 0)
    {
        printf("\nGrammar verification successful!\n");
        printf("Productions: %d\n", PRODUCTION_COUNT);
        printf("Non-terminals: %d\n", NT_COUNT);
        printf("Terminals: %d\n", T_COUNT);
        printf("Epsilon productions: %d\n", epsilonCount);
        printf("Maximum RHS length: %d\n", maxLength);

        return 1;
    }

    printf("\nGrammar verification failed: %d error(s).\n", errors);

    return 0;
}


int main(void)
{
    initializeGrammar();

    verifyGrammar();

    return 0;
}
