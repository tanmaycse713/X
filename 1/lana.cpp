#include <bits/stdc++.h>
using namespace std;
string code;
vector<pair<string, string>> tokens;
bool isKeyword(string s){
    set<string> kw = {"int", "float", "char", "if", "else", "while", "for", "return", "using", "namespace", "std"};
    return kw.count(s);
}
void analyzeCode()
{
    for (int i = 0; i < code.length();){
        if (isspace(code[i])){
            i++;
        }
        else if (code[i] == '#'){
            string val = "";
            while (i < code.length() && code[i] != '\n')
            {
                val += code[i++];
            }
            tokens.push_back({"PREPROCESSOR", val});
        }
        else if (isalpha(code[i])){
            string val = "";
            while (i < code.length() && isalnum(code[i]))
            {
                val += code[i++];
            }

            if (isKeyword(val))
                tokens.push_back({"KEYWORD", val});
            else
                tokens.push_back({"IDENTIFIER", val});
        }
        else if (isdigit(code[i])){
            string val = "";
            while (i < code.length() && isdigit(code[i]))
            {
                val += code[i++];
            }
            tokens.push_back({"NUMBER", val});
        }
        else{
            string val(1, code[i]);

            if (string("+-*/=<>!").find(code[i]) != string::npos)
                tokens.push_back({"OPERATOR", val});
            else
                tokens.push_back({"PUNCTUATOR", val});

            i++;
        }
    }
}
int main()
{
    ifstream fin("input.cpp");
    string line;
    while (getline(fin, line)){
        code += line + "\n";
    }
    analyzeCode();
    ofstream fout("output.txt");
    for (auto t : tokens){
        fout << "[" << t.first << "] \t" << t.second << "\n";
    }
    return 0;
}