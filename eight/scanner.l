%{
#include "parser.tab.h"
#include <stdlib.h>
%}

%%
[0-9]+        { yylval.val = atoi(yytext); return NUMBER; }
[a-zA-Z]+     { return ID; }
[ \t\r]       ;                  /* ignore spaces */
\n            return '\n';       /* IMPORTANT: send newline to parser */

"+"           return '+';
"-"           return '-';
"*"           return '*';
"/"           return '/';
"%"           return '%';
"("           return '(';
")"           return ')';

.             return yytext[0];
%%

int yywrap() {
    return 1;
}