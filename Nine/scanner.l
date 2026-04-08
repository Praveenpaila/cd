%{
#include "parser.tab.h"
#include <stdlib.h>
#include <string.h>
%}

%%
[0-9]+      { yylval.str = strdup(yytext); return NUMBER; }
[a-zA-Z]+   { yylval.str = strdup(yytext); return ID; }

[ \t]       ;           /* ignore spaces */
\n          return '\n';

"+" return '+';
"-" return '-';
"*" return '*';
"/" return '/';
"%" return '%';
"(" return '(';
")" return ')';

. { printf("Invalid character\n"); }
%%

int yywrap() {
    return 1;
}



