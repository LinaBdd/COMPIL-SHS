#ifndef FIRST_FOLLOW_H
#define FIRST_FOLLOW_H

#include "grammar.h"

extern int nullable[NT_COUNT];
extern int debut[NT_COUNT][T_COUNT];
extern int suivant[NT_COUNT][T_COUNT];

void computeNullable(void);
void computeFirst(void);
void computeFollow(void);
void printSet(const char *name, const int set[T_COUNT]);
#endif