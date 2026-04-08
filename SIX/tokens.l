%{
#include <stdio.h>
%}

digit   [0-9]
letter  [a-zA-Z]
id      {letter}({letter}|{digit})*

%%

int|float|char|double|if|else|while|for|return   { printf("Keyword: %s\n", yytext); }

{id}                                            { printf("Identifier: %s\n", yytext); }

{digit}+                                        { printf("Number: %s\n", yytext); }

"+"|"-"|"*"|"/"|"="|"<"|">"                     { printf("Operator: %s\n", yytext); }

["(){};,"]                                      { printf("Delimiter: %s\n", yytext); }

[ \t\n]+   ;

.                                               { printf("Unknown: %s\n", yytext); }

%%

int main()
{
    yylex();
    return 0;
}

int yywrap()
{
    return 1;
}
