%{
#include <stdio.h>
#include <stdlib.h>

int yylex();
void yyerror(const char *s);
%}

%union {
    int val;
}

%token <val> NUMBER
%token ID
%type <val> E

%left '+' '-'
%left '*' '/' '%'

%%

input: 
      /* empty */
    | input line
    ;

line:
      E '\n'   { printf("Result: %d\n", $1); }
    ;

E : E '+' E       { $$ = $1 + $3; }
  | E '-' E       { $$ = $1 - $3; }
  | E '*' E       { $$ = $1 * $3; }
  | E '/' E       {
        if ($3 == 0) {
            yyerror("division by zero");
            $$ = 0;
        } else {
            $$ = $1 / $3;
        }
    }
  | E '%' E       {
        if ($3 == 0) {
            yyerror("modulo by zero");
            $$ = 0;
        } else {
            $$ = $1 % $3;
        }
    }
  | '(' E ')'     { $$ = $2; }
  | NUMBER        { $$ = $1; }
  | ID            { $$ = 0; }
  ;

%%

void yyerror(const char *s) {
    printf("Error: %s\n", s);
}

int main() {
    printf("Enter expressions (Ctrl+D to exit):\n");
    yyparse();
    return 0;
}