
%{
#include <stdio.h>
#include <stdlib.h>

int  yylex(void);
void yyerror(const char *msg);

extern FILE *yyin;
extern int   print_tokens;         /* afficher token */
extern int   lex_errors;           /* nombre d'erreurs lexicales */
extern void  displaySymbols(void); /* affiche la table des symboles */

const char *filename = "Test";     /* nom du fichier analyse */
int syntax_errors = 0;             /* nombre d'erreurs de syntaxe signalees */
%}

%locations
%define parse.error simple

/* tokens */
%token KW_HOME KW_VAR KW_CONST KW_SENSOR KW_DEVICE
%token KW_IF KW_THEN KW_ELSE KW_WHILE
%token KW_READ KW_PRINT KW_LISTEN KW_TURN_ON KW_TURN_OFF KW_SET
%token KW_TRUE KW_FALSE KW_AND KW_OR KW_NOT
%token KW_INTEGER KW_FLOAT KW_BOOLEAN KW_STRING
%token KW_LIGHT KW_HEATER KW_AIR_COND KW_DOOR
%token KW_MOTION KW_TEMPERATURE KW_HUMIDITY
%token ID INT_CST FLOAT_CST STRING_CST
%token EQ NEQ LE GE LT GT ASSIGN PLUS MINUS MUL DIV
%token LPAREN RPAREN LBRACE RBRACE LBRACKET RBRACKET SEMI COLON COMMA

%%

/* programme doit commencer par home */
program
    : KW_HOME ID LBRACE item_list RBRACE      
    ;


item_list
    : decl item_list                        
    | stmt item_list                         
    | error SEMI item_list  { yyerrok; }     
    | %empty                                  
    ;

/* declarations */
decl
    : KW_VAR    ID COLON type suite_var                
    | KW_CONST  ID COLON type ASSIGN expr SEMI         
    | KW_DEVICE ID COLON devtype SEMI                 
    | KW_SENSOR ID COLON senstype SEMI                  
    ;

suite_var
    : SEMI                                             
    | ASSIGN expr SEMI                                  
    | LBRACKET INT_CST RBRACKET SEMI                    
    ;

type    : KW_INTEGER | KW_FLOAT | KW_BOOLEAN | KW_STRING ;      
devtype : KW_LIGHT | KW_HEATER | KW_AIR_COND | KW_DOOR ;         
senstype: KW_MOTION | KW_TEMPERATURE | KW_HUMIDITY ;            

/* instructions */
stmt_list
    : stmt stmt_list                          
    | error SEMI stmt_list  { yyerrok; }     
    | %empty                                  
    ;

block
    : LBRACE stmt_list RBRACE                 
    ;


stmt
    : ID suite_id                                         
    | KW_READ LPAREN ID suite_read                        
    | KW_PRINT LPAREN expr RPAREN SEMI                    
    | KW_LISTEN LPAREN ID RPAREN SEMI                     
    | KW_TURN_ON  LPAREN ID RPAREN SEMI                   
    | KW_TURN_OFF LPAREN ID RPAREN SEMI                   
    | KW_SET LPAREN ID COMMA expr RPAREN SEMI            
    | if_stmt                                             
    | while_stmt                                          
    ;

suite_id
    : ASSIGN expr SEMI                                   
    | LBRACKET expr RBRACKET ASSIGN expr SEMI             
    ;

suite_read
    : RPAREN SEMI                                         
    | LBRACKET expr RBRACKET RPAREN SEMI                  
    ;


if_stmt
    : KW_IF LPAREN expr RPAREN KW_THEN block suite_if     
    ;

suite_if
    : KW_ELSE block                                       
    | %empty                                              
    ;

while_stmt
    : KW_WHILE LPAREN expr RPAREN block                   
    ;


expr
    : expr_et expr_reste                     
    ;
expr_reste
    : KW_OR expr_et expr_reste                
    | %empty                                  
    ;

expr_et
    : expr_non expr_et_reste                  
    ;
expr_et_reste
    : KW_AND expr_non expr_et_reste           
    | %empty
    ;

expr_non
    : KW_NOT expr_non                        
    | expr_rel                                
    ;

expr_rel
    : expr_add suite_rel                      
    ;
suite_rel
    : op_rel expr_add                         
    | %empty                                  
    ;

op_rel
    : EQ | NEQ | LT | GT | LE | GE            
    ;

expr_add
    : expr_mul expr_add_reste                 
    ;
expr_add_reste
    : PLUS  expr_mul expr_add_reste           
    | MINUS expr_mul expr_add_reste           
    | %empty
    ;

expr_mul
    : expr_unaire expr_mul_reste              
    ;
expr_mul_reste
    : MUL expr_unaire expr_mul_reste          
    | DIV expr_unaire expr_mul_reste          
    | %empty
    ;

expr_unaire
    : MINUS expr_unaire                      
    | primaire                                
    ;

primaire
    : INT_CST                                 
    | FLOAT_CST                               
    | STRING_CST                             
    | KW_TRUE                                 
    | KW_FALSE                                
    | ID suite_primaire                       
    | LPAREN expr RPAREN                      
    ;
suite_primaire
    : LBRACKET expr RBRACKET                  
    | %empty                                 
    ;

%%

void yyerror(const char *msg)
{
    (void)msg;
    syntax_errors++;
    fprintf(stderr, "File \"%s\", line %d, character %d: syntax error\n",
            filename, yylloc.first_line, yylloc.first_column);
}





int main(int argc, char **argv)
{
    const char *file = NULL;

    for (int i = 1; i < argc; i++) {
        if (argv[i][0] == '-' && argv[i][1] == 'l') print_tokens = 1;
        else file = argv[i];
    }
    if (file) {
        yyin = fopen(file, "r");
        if (!yyin) { perror(file); return 1; }
        filename = file;
    }

    if (print_tokens) while (yylex() != 0) ;
    else              yyparse();

    if (lex_errors || syntax_errors) {
        fprintf(stderr, "\n%d lexical error(s), %d syntax error(s).\n", lex_errors, syntax_errors);
        displaySymbols();
        return 1;
    }
    if (!print_tokens) puts("Syntax OK.");
    displaySymbols();
    return 0;
}
