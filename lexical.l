%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#define MAX_ID_LEN   20
#define MAX_INT      100



const char *filename = "Test";


typedef struct Symbol{
  char name[21];
  int line;
  struct Symbol *next;

}Symbol;


static Symbol *head = NULL, *tail = NULL;


void insertSymbol(const char *name , int line){
  for(Symbol *s = head ; s; s =s->next)
     if(!strcmp(s->name , name)) return;
  Symbol *s = calloc(1 , sizeof *s);
  if(!s) exit(1);
  snprintf(s->name, sizeof s-> name , "%s", name);
  s->line = line;
  if(tail) tail->next = s ; else head =s;
  tail =s;

}




void displaySymbols(void){
 puts("\n Symbol Table  \n Name           kind type First Line ");
 while (head) {
   Symbol *s = head;
   printf("%-20s  ID   -     %d\n ", s->name , s->line);
   head = s->next;
   free(s);

}

tail = NULL;


}




#define  afficher(name)  printf("%s\n", name);

%}

%option noyywrap nounput noinput yylineno

L   [A-Za-z]
C   [0-9]
T   _

%%


[ \t\r]+                 { /*espace donc on ignore */ }
\n                       {/*nouvelle ligne : ignoree , yylineno s incremente tout seul */}



"//"[^\n]*               { /*commentaire ignore*/ }

 /* mots cles doivent preceder les ids */
"HOME"                   { afficher("KW_HOME"); }
"VAR"                    { afficher("KW_VAR"); }
"CONST"                  { afficher("KW_CONST"); }
"SENSOR"                 { afficher("KW_SENSOR"); }
"DEVICE"                 { afficher("KW_DEVICE"); }
"IF"                     { afficher("KW_IF"); }
"THEN"                   { afficher("KW_THEN"); }
"ELSE"                   { afficher("KW_ELSE"); }
"WHILE"                  { afficher("KW_WHILE"); }
"READ"                   { afficher("KW_READ"); }
"PRINT"                  { afficher("KW_PRINT"); }
"LISTEN"                 { afficher("KW_LISTEN"); }
"TURN_ON"                { afficher("KW_TURN_ON"); }
"TURN_OFF"               { afficher("KW_TURN_OFF"); }
"SET"                    { afficher("KW_SET"); }
"TRUE"                   { afficher("KW_TRUE"); }
"FALSE"                  { afficher("KW_FALSE"); }
"AND"                    { afficher("KW_AND"); }
"OR"                     { afficher("KW_OR"); }
"NOT"                    { afficher("KW_NOT"); }

 /* types de donnees */
"INTEGER"                { afficher("KW_INTEGER"); }
"FLOAT"                  { afficher("KW_FLOAT"); }
"BOOLEAN"                { afficher("KW_BOOLEAN"); }
"STRING"                 { afficher("KW_STRING"); }

 /* types d appareils */
"LIGHT"                  { afficher("KW_LIGHT"); }
"HEATER"                 { afficher("KW_HEATER"); }
"AIR_CONDITIONER"        { afficher("KW_AIR_COND"); }
"DOOR"                   { afficher("KW_DOOR"); }

 /* types de capteurs */
"MOTION"                 { afficher("KW_MOTION"); }
"TEMPERATURE"            { afficher("KW_TEMPERATURE"); }
"HUMIDITY"               { afficher("KW_HUMIDITY"); }

 /* identificateurs  */
{L}({L}|{C}|{T})*        {
                            if (yyleng > MAX_ID_LEN)
                                printf("identifier too long %s\n", yytext);
                            else {

                                afficher("ID");
                                insertSymbol(yytext, yylineno);
                            }
                         }

 /* float or integer */
{C}+"."{C}+              { afficher("FLOAT"); }
{C}+                     {
                            if (yyleng > 5 ||atol(yytext) > MAX_INT)
                                printf("integer out of range %s\n", yytext);
                            else
                                printf("INT");
                         }

 /* cas d erreur type de nombre non reconnu , identifier non reconnu car il commence par un chiffre*/
{C}+"."                { printf("malformed float %s\n", yytext); }
{C}+{L}({L}|{C}|{T})*    { printf("invalid identifier %s\n", yytext); }

 /* strings */

\"[^\"\n]*\"             { afficher("STRING_CST"); }
\"[^\"\n]*               { printf("unterminated string %s\n", yytext); }

 /* operators */
"=="                     { afficher("EQ"); }
"!="                     { afficher("NEQ"); }
"<="                     { afficher("LE"); }
">="                     { afficher("GE"); }
"<"                      { afficher("LT"); }
">"                      { afficher("GT"); }
"="                      { afficher("ASSIGN"); }
"+"                      { afficher("PLUS"); }
"-"                      { afficher("MINUS"); }
"*"                      {afficher("MUL"); }
"/"                      { afficher("DIV"); }

 /* separateurs */
"("                      { afficher("LPAREN"); }
")"                      { afficher("RPAREN"); }
"{"                      { afficher("LBRACE"); }
"}"                      { afficher("RBRACE"); }
"["                      { afficher("LBRACKET"); }
"]"                      { afficher("RBRACKET"); }
";"                      { afficher("SEMI"); }
":"                      { afficher("COLON"); }
","                      { afficher("COMMA"); }

 /* tout autre caractere non reconnu */
.                        { printf("unknown character %s\n ", yytext); }

%%

int main(int argc, char **argv)
{
    if (argc > 1) {
        yyin = fopen(argv[1], "r");
        if (!yyin) { perror(argv[1]); return 1; }
        filename = argv[1];
    }
    yylex();
    displaySymbols();
    return 0;
}