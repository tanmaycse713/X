%{
#include <iostream>
using namespace std;
%}

%%
#.*                                 { cout << "Preprocessor : " << yytext << "\n"; }

int|float|char|double|if|else|while|for|class|return|void|using|namespace|std|main|string   { cout << "Keyword : " << yytext << "\n"; }

[0-9]+[a-zA-Z_][a-zA-Z0-9_]*        { cout << "Invalid Identifier : " << yytext << "\n"; }

[0-9]+                              { cout << "Number : " << yytext << "\n"; }

[a-zA-Z_][a-zA-Z0-9_]*              { cout << "Identifier : " << yytext << "\n"; }

"=="|"!="|"<="|">="|"::"|[+\-*/=<>%] { cout << "Operator : " << yytext << "\n"; }

[(){};,]                            { cout << "Symbol : " << yytext << "\n"; }

\"[^\"]*\"                          { cout << "String Literal : " << yytext << "\n"; }

[ \t\n]+                            {}

.                                   { cout << "Invalid Character : " << yytext << "\n"; }
%%
int yywrap() {
    return 1;
}
int main()
{
	yyin = fopen("input.cpp", "r");
	yylex();
    fclose(yyin);
    return 0;
}