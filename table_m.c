
#include <stdio.h>
#include "grammar.h"
#include "first_follow.h"
#include "table_m.h"
extern const char *terminalNames[T_COUNT];
extern const char *ntNames[NT_COUNT];

int TAnalyse[NT_COUNT][T_COUNT];

void initializeTable(void) {
    int i, j;
    for (i = 0; i < NT_COUNT; i++) {
        for (j = 0; j < T_COUNT; j++) {
            TAnalyse[i][j] = -1;
        }
    }
}
static void computeSelect(int r, int select[T_COUNT]) {
    Production *p = &productions[r];

    for (int t = 0; t < T_COUNT; t++)
        select[t] = 0;

    for (int k = 0; k < p->length; k++) {
        Symbol s = p->right[k];
    // CASE 1: The symbol is a terminal
        if (s.type == TERMINAL) {
            select[s.id] = 1;
            return;
        }
    //CASE 2: The symbol is a non-terminal on utilise ensemble debut 
    
        for (int t = 0; t < T_COUNT; t++)
            if (debut[s.id][t])
                select[t] = 1;

        if (!nullable[s.id])
            return;
    }

    /* the whole right side can be empty */
    //on utilise  les suivant 
    for (int t = 0; t < T_COUNT; t++)
        if (suivant[p->left][t])
            select[t] = 1;
}


int remplirTable(void) {
  int Count_Conflict = 0;
  int select[T_COUNT];
  for (int i = 0; i < PRODUCTION_COUNT; i++) {
        int left = productions[i].left;
        computeSelect(i, select);

        for (int t = 0; t < T_COUNT; t++) {
            if (!select[t])
                continue;

            if (TAnalyse[left][t] != -1) {
                printf("Conflict: non-terminal %d, terminal %d, rules %d and %d\n",
                       left, t, TAnalyse[left][t] + 1, i + 1);
                Count_Conflict++;
            } else {
                TAnalyse[left][t] = i;
            }
        }
    }
    return Count_Conflict;
}

void printTable(void) {
    const int PAR_BLOC = 8;

    for (int debutBloc = 0; debutBloc < T_COUNT; debutBloc += PAR_BLOC) {
        int finBloc = debutBloc + PAR_BLOC;
        if (finBloc > T_COUNT)
            finBloc = T_COUNT;

        /* ligne des terminaux */
        printf("\n%-16s", "");
        for (int j = debutBloc; j < finBloc; j++)
            printf("%-13s", terminalNames[j]);
        printf("\n");

        /* une ligne par non-terminal */
        for (int i = 0; i < NT_COUNT; i++) {
            printf("%-16s", ntNames[i]);
            for (int j = debutBloc; j < finBloc; j++)
                printf("%-13d", TAnalyse[i][j]);
            printf("\n");
        }
    }
}