%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "shs.tab.h"       


#define MAX_ID_LEN   20
#define MAX_INT      100



extern const char *filename;  
int lex_errors   = 0;         
int print_tokens = 0;         

static int col = 1;           

#define YY_USER_ACTION                                   
    yylloc.first_line   = yylineno;                      
    yylloc.first_column = col;                           
    yylloc.last_line    = yylineno;                      
    yylloc.last_column  = col + yyleng;                 
    col += yyleng;

static void lex_error(const char *msg);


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





#define  afficher(t)  do { if (print_tokens) printf("%s\n", #t); return t; } while (0)

%}

%option noyywrap nounput noinput yylineno

L   [A-Za-z]
C   [0-9]
T   _

%%


[ \t\r]+                 { /*espace donc on ignore */ }
\n                       { col = 1; /* [MODIF] nouvelle ligne : on revient a la colonne 1 */ }
<<EOF>>                  { /* [AJOUT] fin de fichier : position juste apres le dernier caractere */
                            yylloc.first_line = yylineno; yylloc.first_column = col;
                            yylloc.last_line  = yylineno; yylloc.last_column  = col;
                            return 0;
                         }



"//"[^\n]*               { /*commentaire ignore*/ }

 /* mots cles doivent preceder les ids */
"HOME"                   { afficher(KW_HOME); }
"VAR"                    { afficher(KW_VAR); }
"CONST"                  { afficher(KW_CONST); }
"SENSOR"                 { afficher(KW_SENSOR); }
"DEVICE"                 { afficher(KW_DEVICE); }
"IF"                     { afficher(KW_IF); }
"THEN"                   { afficher(KW_THEN); }
"ELSE"                   { afficher(KW_ELSE); }
"WHILE"                  { afficher(KW_WHILE); }
"READ"                   { afficher(KW_READ); }
"PRINT"                  { afficher(KW_PRINT); }
"LISTEN"                 { afficher(KW_LISTEN); }
"TURN_ON"                { afficher(KW_TURN_ON); }
"TURN_OFF"               { afficher(KW_TURN_OFF); }
"SET"                    { afficher(KW_SET); }
"TRUE"                   { afficher(KW_TRUE); }
"FALSE"                  { afficher(KW_FALSE); }
"AND"                    { afficher(KW_AND); }
"OR"                     { afficher(KW_OR); }
"NOT"                    { afficher(KW_NOT); }

 /* types de donnees */
"INTEGER"                { afficher(KW_INTEGER); }
"FLOAT"                  { afficher(KW_FLOAT); }
"BOOLEAN"                { afficher(KW_BOOLEAN); }
"STRING"                 { afficher(KW_STRING); }

 /* types d appareils */
"LIGHT"                  { afficher(KW_LIGHT); }
"HEATER"                 { afficher(KW_HEATER); }
"AIR_CONDITIONER"        { afficher(KW_AIR_COND); }
"DOOR"                   { afficher(KW_DOOR); }

 /* types de capteurs */
"MOTION"                 { afficher(KW_MOTION); }
"TEMPERATURE"            { afficher(KW_TEMPERATURE); }
"HUMIDITY"               { afficher(KW_HUMIDITY); }

 /* identificateurs  */
{L}({L}|{C}|{T})*        {
                            if (yyleng > MAX_ID_LEN) {
                                lex_error("identifier too long");   
                                return ID;                          
                            } else {

                                insertSymbol(yytext, yylineno);
                                afficher(ID);
                            }
                         }

 /* float or integer */
{C}+"."{C}+              { afficher(FLOAT_CST); }
{C}+                     {
                            if (yyleng > 5 ||atol(yytext) > MAX_INT) {
                                lex_error("integer out of range");
                                return INT_CST;
                            } else
                                afficher(INT_CST);
                         }

 /* cas d erreur type de nombre non reconnu , identifier non reconnu car il commence par un chiffre*/
{C}+"."                { lex_error("malformed float"); return FLOAT_CST; }
{C}+{L}({L}|{C}|{T})*    { lex_error("invalid identifier"); return ID; }

 /* strings */

\"[^\"\n]*\"             { afficher(STRING_CST); }
\"[^\"\n]*               { lex_error("unterminated string"); return STRING_CST; }

 /* operators */
"=="                     { afficher(EQ); }
"!="                     { afficher(NEQ); }
"<="                     { afficher(LE); }
">="                     { afficher(GE); }
"<"                      { afficher(LT); }
">"                      { afficher(GT); }
"="                      { afficher(ASSIGN); }
"+"                      { afficher(PLUS); }
"-"                      { afficher(MINUS); }
"*"                      { afficher(MUL); }
"/"                      { afficher(DIV); }

 /* separateurs */
"("                      { afficher(LPAREN); }
")"                      { afficher(RPAREN); }
"{"                      { afficher(LBRACE); }
"}"                      { afficher(RBRACE); }
"["                      { afficher(LBRACKET); }
"]"                      { afficher(RBRACKET); }
";"                      { afficher(SEMI); }
":"                      { afficher(COLON); }
","                      { afficher(COMMA); }

 /* tout autre caractere non reconnu */
.                        {
                            char msg[48];
                            snprintf(msg, sizeof msg, "unknown character '%s'", yytext);
                            lex_error(msg);
                         }

%%

static void lex_error(const char *msg)
{
    lex_errors++;
    fprintf(stderr, "File \"%s\", line %d, character %d: lexical error: %s\n",
            filename, yylloc.first_line, yylloc.first_column, msg);
}

