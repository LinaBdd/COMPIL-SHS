/* test_grammar.c : verifie la partie A seule */
#include <stdio.h>
#include "grammar.h"

int main(void)
{
    initializeGrammar();
    verifyGrammar();
    printf("\n");
    printGrammar();
    return 0;
}
