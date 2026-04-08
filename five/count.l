%{
#include <stdio.h>

int chars = 0;
int words = 0;
int lines = 0;
int blanks = 0;
%}

%%

[ \t]      { blanks++; chars++; }     /* spaces and tabs */
\n         { lines++; chars++; }      /* newline */
[a-zA-Z0-9]+ { words++; chars += yyleng; }  /* word */
.          { chars++; }               /* any other character */

%%

int yywrap() {
    return 1;
}

int main() {
    printf("Enter text (Ctrl+D to end input):\n");
    yylex();

    printf("\nCharacters: %d\n", chars);
    printf("Words: %d\n", words);
    printf("Lines: %d\n", lines);
    printf("Blanks: %d\n", blanks);

    return 0;
}