#include <stdio.h>
#include "first_follow.h"
#include "grammar.h"

int nullable[NT_COUNT] = {0};
int debut[NT_COUNT][T_COUNT] = {0};
int suivant[NT_COUNT][T_COUNT] = {0};

void computeNullable(void) {

    //: Initialize all non-terminals as NOT nullable
    for (int i = 0; i < NT_COUNT; i++) {
        nullable[i] = 0;
    }

    int changed;

    //: Repeat until no more changes occur
    do {

        changed = 0;

        // Go through all 49 grammar productions
        for (int i = 0; i < PRODUCTION_COUNT; i++) {

            Production *p = &productions[i];

            int allNullable = 1;

            // Examine every symbol on the right-hand side
            for (int j = 0; j < p->length; j++) {

                Symbol s = p->right[j];
                // A terminal cannot produce epsilon
                // A non-terminal can disappear only if nullable[id] = 1
                if (s.type == TERMINAL || nullable[s.id] == 0) {

                    allNullable = 0;

                    break;
                }
            }

            // If the entire right-hand side can disappear
            // AND the left-hand non-terminal is not already nullable
            if (allNullable && nullable[p->left] == 0) {

                nullable[p->left] = 1;

                changed = 1;
            }
        }

    // Repeat if at least one nullable value changed
    } while (changed);
}



void computeFirst(void) {

    int changed;

    // Initialize all DEBUT sets
    for (int i = 0; i < NT_COUNT; i++) {
        for (int j = 0; j < T_COUNT; j++) {
            debut[i][j] = 0;
        }
    }

    // Repeat until no new terminal is added
    do {
        changed = 0;

        // Visit every grammar production
        for (int i = 0; i < PRODUCTION_COUNT; i++) {

            Production *p = &productions[i];

            // Examine symbols on the right-hand side
            for (int j = 0; j < p->length; j++) {

                Symbol s = p->right[j];

                // CASE 1: The symbol is a terminal
                if (s.type == TERMINAL) {

                    // Add terminal to DEBUT(left)
                    if (debut[p->left][s.id] == 0) {
                        debut[p->left][s.id] = 1;
                        changed = 1;
                    }

                    // A terminal cannot generate epsilon
                    break;
                }

                // CASE 2: The symbol is a non-terminal
                else {

                    // Copy DEBUT(s) into DEBUT(left)
                    for (int k = 0; k < T_COUNT; k++) {

                        if (debut[s.id][k] == 1 &&
                            debut[p->left][k] == 0) {

                            debut[p->left][k] = 1;
                            changed = 1;
                        }
                    }

                    // If s is not nullable, stop here
                    if (nullable[s.id] == 0) {
                        break;
                    }

                    // Otherwise, continue to the next symbol
                }
            }
        }

    } while (changed);
}



void computeFollow(void) {

    int changed;

    // Initialize all SUIVANT sets
    for (int i = 0; i < NT_COUNT; i++) {
        for (int j = 0; j < T_COUNT; j++) {
            suivant[i][j] = 0;
        }
    }

    // The start symbol is followed by end-of-input #
    suivant[startSymbol][END_MARKER] = 1;

    do {
        changed = 0;

        // Visit every production
        for (int i = 0; i < PRODUCTION_COUNT; i++) {

            Production *p = &productions[i];

            // Find each non-terminal on the right-hand side
            for (int j = 0; j < p->length; j++) {

                Symbol s = p->right[j];

                // SUIVANT is calculated only for non-terminals
                if (s.type != NON_TERMINAL) {
                    continue;
                }

                // Assume all symbols after s can disappear
                int suffixNullable = 1;

                // Examine every symbol after s
                for (int k = j + 1; k < p->length; k++) {

                    Symbol next = p->right[k];

                    // CASE 1: A terminal follows s
                    if (next.type == TERMINAL) {

                        if (suivant[s.id][next.id] == 0) {
                            suivant[s.id][next.id] = 1;
                            changed = 1;
                        }

                        // Terminal cannot disappear
                        suffixNullable = 0;
                        break;
                    }

                    // CASE 2: A non-terminal follows s
                    else {

                        // Add DEBUT(next) to SUIVANT(s)
                        for (int t = 0; t < T_COUNT; t++) {

                            if (debut[next.id][t] == 1 &&
                                suivant[s.id][t] == 0) {

                                suivant[s.id][t] = 1;
                                changed = 1;
                            }
                        }

                        // Stop if the next symbol cannot disappear
                        if (nullable[next.id] == 0) {
                            suffixNullable = 0;
                            break;
                        }
                    }
                }

                // CASE 3:
                // If everything after s can disappear,
                // add SUIVANT(left) to SUIVANT(s)
                if (suffixNullable == 1) {

                    for (int t = 0; t < T_COUNT; t++) {

                        if (suivant[p->left][t] == 1 &&
                            suivant[s.id][t] == 0) {

                            suivant[s.id][t] = 1;
                            changed = 1;
                        }
                    }
                }
            }
        }

    } while (changed);
}

const char *terminalNames[T_COUNT] = {
    "KW_HOME", "ID", "LBRACE", "RBRACE",
    "KW_VAR", "COLON", "KW_DEVICE", "SEMI",
    "ASSIGN", "KW_INTEGER", "KW_FLOAT",
    "KW_BOOLEAN", "KW_LIGHT", "KW_HEATER",
    "KW_PRINT", "LPAREN", "RPAREN",
    "KW_TURN_ON", "KW_TURN_OFF", "KW_IF",
    "KW_THEN", "KW_ELSE", "KW_WHILE",
    "EQ", "NEQ", "LT", "GT", "LE", "GE",
    "PLUS", "MINUS", "MUL", "DIV",
    "INT_CST", "FLOAT_CST", "KW_TRUE",
    "KW_FALSE", "#"
};

void printSet(const char *name, const int set[T_COUNT]) {

    printf("%s = { ", name);

    int first = 1;

    for (int i = 0; i < T_COUNT; i++) {

        if (set[i] == 1) {

            if (!first) {
                printf(", ");
            }

            printf("%s", terminalNames[i]);
            first = 0;
        }
    }

    printf(" }\n");
}