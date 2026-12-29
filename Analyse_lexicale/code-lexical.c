#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#define MAX_STATES 1024
#define MAX_TRANSITIONS 8192
#define MAX_AFD 512
#define ASCII 128
#define EPSILON (-1)
#define MAX_ID_LEN 20
#define MAX_INT 100
#define LIMIT 2000

// les structures de données

typedef struct {
    int from;
    int to;
    int symbol;
} Transition;

typedef struct {
    int nb_state;
    int nb_transition;
    Transition transitions[MAX_TRANSITIONS];
    int finalStates[MAX_STATES];
} AFN;

typedef struct {
    int start;
    int end;
} Fragment;

typedef struct {
    int count;
    int suiv[MAX_AFD][ASCII];
    int finalStates[MAX_AFD];
    unsigned char sets[MAX_AFD][MAX_STATES];
} AFD;

typedef struct {
    const char *name;
    const char *regex;
} Rule;

extern const Rule rules[];
extern const int ruleCount;

//Functions

void initNFA(AFN *n)
{
    n->nb_state = 0;
    n->nb_transition = 0;
}


int createState(AFN *n)
{
    if (n->nb_state >= MAX_STATES)
    {
        fprintf(stderr, "Exceeded the number of states\n");
        exit(1);
    }

    n->finalStates[n->nb_state] = -1;

    return n->nb_state++;
}

void addTransition(AFN *n, int from, int to, int symbol)
{
    if (n->nb_transition >= MAX_TRANSITIONS)
    {
        fprintf(stderr, "Exceeded the number of transitions \n");
        exit(1);
    }
    n->transitions[n->nb_transition].from=from;
    n->transitions[n->nb_transition].symbol=symbol;
    n->transitions[n->nb_transition].to=to;

    n->nb_transition++;
}


Fragment createFragment(AFN *n, int symbol)
{
    Fragment f;

    f.start = createState(n);
    f.end = createState(n);

    addTransition(n, f.start, f.end, symbol);

    return f;
}

Fragment concatenate(AFN *n, Fragment a, Fragment b)
{
    addTransition(n, a.end, b.start, EPSILON);
    Fragment f;
    f.start = a.start;
    f.end = b.end;
    
    return f;
}



Fragment unionFragments(AFN *n, Fragment a, Fragment b){
int c = createState(n);
int d = createState(n);
Fragment f;
f.start = c;
f.end=d;

addTransition(n,f.start,a.start,EPSILON);
addTransition(n,f.start,b.start,EPSILON);
addTransition(n,a.end,f.end,EPSILON);
addTransition(n,b.end,f.end,EPSILON);

return f;   
}


Fragment positiveClosure(AFN *n, Fragment a){
int c = createState(n);
int d = createState(n);
Fragment f;
f.start = c;
f.end=d;  
addTransition(n,f.start,a.start,EPSILON);
addTransition(n,a.end,f.end,EPSILON);
addTransition(n,a.end,a.start,EPSILON);
return f;
}


Fragment Etoile(AFN *n, Fragment a){
int c = createState(n);
int d = createState(n);
Fragment f;
f.start = c;
f.end=d;  
addTransition(n,f.start,a.start,EPSILON);
addTransition(n,a.end,f.end,EPSILON);
addTransition(n,a.end,a.start,EPSILON);
addTransition(n,f.start,f.end,EPSILON);
return f;
}

void displayNFA(const AFN *n, int start){
    printf("The number of states is %d \n",n->nb_state);
    printf("The number of transitions is %d \n",n->nb_transition);
    for (int i = 0; i < n->nb_transition; i++)
    {
        Transition t = n->transitions[i];
        printf("q%d -- ", t.from);
        if (t.symbol == EPSILON)
            printf("epsilon");
        else
            printf("%d", t.symbol);

        printf(" --> q%d\n", t.to);
    }
    
    
    }

    // Regular expressions

    int isOperand(char c){
    if ((c >= 'a' && c <= 'z') ||
        (c >= 'A' && c <= 'Z') ||
        (c >= '0' && c <= '9') ||
        c == '_')
    {
        return 1;
    }
    else
    {
        return 0;
    }
   }


   int needsConcatenation(char a, char b)
{
    if ((isOperand(a) || a == ')' || a == '*' || a == '+')
        &&
        (isOperand(b) || b == '('))
    {
        return 1;
    }
    else
    {
        return 0;
    }
}


void insertConcatenation(char *regex, char *result)
{
    int j = 0;

    for (int i = 0; regex[i] != '\0'; i++)
    {
        result[j] = regex[i];
        j++;

        if (regex[i + 1] != '\0')
        {
            if (needsConcatenation(regex[i], regex[i + 1]))
            {
                result[j] = '&';
                j++;
            }
        }
    }

    result[j] = '\0';
}


// Post fix method

int priority(char c)
{
    switch (c)
    {
        case '+':
        case '*':
            return 3;

        case '&':
            return 2;

        case '|':
            return 1;

        case '(':
        case ')':
            return 0;

        default:
            return -1;
    }
}



/*PostFix logic :
Number or letter: write it to the output.
(: push it.
): pop operators to the output until you reach (, then discard both parentheses.
Operator: first pop any operators on top with higher or equal priority, then push the new one. Stop at a (.
End: pop everything left.

////////Note : We can push an operator only if it has strictly higher priority than the one on top
*/

void toPostfix(char *regex, char *result)
{
    char stack[LIMIT];
    int top = 0;
    int j = 0;

    for (int i = 0; regex[i] != '\0'; i++)
    {
        char c = regex[i];

        
        if (isOperand(c))
        {
            result[j] = c;
            j++;
        }

        
        else if (c == '(')
        {
            stack[top] = c;
            top++;
        }

        
        else if (c == ')')
        {
            ///Note: top points to the next empty position, not the last inserted element
            while (top > 0 && stack[top - 1] != '(') 
            {
                result[j] = stack[top - 1];
                j++;
                top--;
            }

            
            if (top > 0)
                top--;
        }

        
        else if (c == '*' || c == '+')
        {
            result[j] = c;
            j++;
        }

        
        else if (c == '&' || c == '|')
        {
            while (top > 0 &&
                   stack[top - 1] != '(' &&
                   priority(stack[top - 1]) >= priority(c))
            {
                result[j] = stack[top - 1];
                j++;
                top--;
            }

            stack[top] = c;
            top++;
        }
    }

    // Empty the remaining stack
    while (top > 0)
    {
        result[j] = stack[top - 1];
        j++;
        top--;
    }
    // Terminate the result string
    result[j] = '\0';
}


Fragment regexToNFA(AFN *n, char *regex){
    
}


//detereminization


static void epsilonTransition(const AFN *n,unsigned char *setOfStates){
    int new_state;
    do{new_state=0;
        for(int i=0;i<n->nb_transition;i++){
            Transition t=n->transitions[i];
            if(t.symbol==EPSILON&&setOfStates[t.from]&&!setOfStates[t.to]){
                setOfStates[t.to]=1;
             new_state=1;
            }
        }
    }while(new_state);} 


    static void charsTransitions(const AFN *n,const unsigned char *set,int c,unsigned char *out){
        for (int i = 0; i < MAX_STATES; i++) {
          out[i] = 0;
        }
        for(int i=0;i<n->nb_transition;i++){
            Transition t=n->transitions[i];
            if(t.symbol==c&&set[t.from]){
              out[t.to]=1;
            }
        
        }
    }


    static int findSet(const AFD *d, const unsigned char *set) {

    for (int i = 0; i < d->count; i++) {

         bool found = true;

        for (int j = 0; j < MAX_STATES; j++) {

            if (d->sets[i][j] != set[j]) {   
                found = false;
            }
        }

        if (found) {
            return i;
        }
    }

    return -1;
}

static int createStateAFD(const AFN *n, AFD *d, const unsigned char *set) {

    if (d->count >= MAX_AFD) {
        fprintf(stderr, "Exceeded the number of states\n");
        exit(1);
    }

    int i = d->count++;

   
    for (int j = 0; j < MAX_STATES; j++) {
        d->sets[i][j] = set[j];
    }

    d->finalStates[i] = -1;

    for (int q = 0; q < n->nb_state; q++) {

        if (set[q] && n->finalStates[q] >= 0 &&
            (d->finalStates[i] < 0 ||
             n->finalStates[q] < d->finalStates[i])) {

            d->finalStates[i] = n->finalStates[q];
        }
    }

    for (int c = 0; c < ASCII; c++) {
        d->suiv[i][c] = -1;
    }

    return i;
}



void nfaToDFA(const AFN *n, int start, AFD *d) {

    unsigned char set[MAX_STATES] = {0};
    unsigned char out[MAX_STATES];

    d->count = 0;

    set[start] = 1;

    epsilonTransition(n, set);

    createStateAFD(n, d, set);

    for (int i = 0; i < d->count; i++) {

        for (int c = 0; c < ASCII; c++) {

            charsTransitions(n, d->sets[i], c, out);

            int nonvide = 0;

            for (int q = 0; q < n->nb_state; q++) {

                if (out[q]) {
                    nonvide = 1;
                }
            }

            if (nonvide == 0) {
                continue;
            }

            epsilonTransition(n, out);

            int j = findSet(d, out);

            if (j == -1) {
                j = createStateAFD(n, d, out);
            }

          
            d->suiv[i][c] = j;
        }
    }
}

void displayDFA(const AFD *d) {

    printf("AFD: %d states, initial D0\n", d->count);

    for (int i = 0; i < d->count; i++) {

        printf("D%d {", i);

        for (int q = 0; q < MAX_STATES; q++) {
            if (d->sets[i][q]) {
                printf(" q%d", q);
            }
        }

        printf(" }");

        if (d->finalStates[i] >= 0) {
            printf(" final=%s", rules[d->finalStates[i]].name);
        }

        puts("");

        for (int c = 0; c < ASCII; c++) {
            if (d->suiv[i][c] >= 0) {
                printf("  %d -> D%d\n", c, d->suiv[i][c]);
            }
        }
    }
}