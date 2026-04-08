%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int yylex();
void yyerror(const char *s);

int temp_count = 1;

/* Generate new temporary */
char* newTemp() {
    char *temp = (char*)malloc(10);
    sprintf(temp, "t%d", temp_count++);
    return temp;
}
%}

%union {
    char* str;
}

%token <str> NUMBER ID
%type <str> E

%left '+' '-'
%left '*' '/' '%'

%%

input:
      E '\n' { printf("\nFinal Result in: %s\n", $1); }
    ;

E : E '+' E {
        char* temp = newTemp();
        printf("(+, %s, %s, %s)\n", $1, $3, temp);
        $$ = temp;
    }
  | E '-' E {
        char* temp = newTemp();
        printf("(-, %s, %s, %s)\n", $1, $3, temp);
        $$ = temp;
    }
  | E '*' E {
        char* temp = newTemp();
        printf("(*, %s, %s, %s)\n", $1, $3, temp);
        $$ = temp;
    }
  | E '/' E {
        char* temp = newTemp();
        printf("(/, %s, %s, %s)\n", $1, $3, temp);
        $$ = temp;
    }
  | E '%' E {
        char* temp = newTemp();
        printf("(%%, %s, %s, %s)\n", $1, $3, temp);
        $$ = temp;
    }
  | '(' E ')' {
        $$ = $2;
    }
  | NUMBER {
        $$ = $1;
    }
  | ID {
        $$ = $1;
    }
;

%%

void yyerror(const char *s) {
    printf("Error: %s\n", s);
}

int main() {
    printf("Enter expression: ");
    yyparse();
    return 0;
}