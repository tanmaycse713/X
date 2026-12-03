#include <bits/stdc++.h>
using namespace std;

string expr, postfix;
vector<vector<string>> tac;

void input()
{
    cin >> expr;
}

int priority(char c)
{
    if (c == '*' || c == '/')
        return 2;
    if (c == '+' || c == '-')
        return 1;
    return 0;
}

void convert()
{
    stack<char> st;

    for (char c : expr)
    {
        if (isalnum(c))
            postfix += c;
        else if (c == '(')
            st.push(c);
        else if (c == ')')
        {
            while (st.top() != '(')
            {
                postfix += st.top();
                st.pop();
            }
            st.pop();
        }
        else
        {
            while (!st.empty() && st.top() != '(' &&
                   priority(st.top()) >= priority(c))
            {
                postfix += st.top();
                st.pop();
            }
            st.push(c);
        }
    }

    while (!st.empty())
    {
        postfix += st.top();
        st.pop();
    }
}

void generate()
{
    stack<string> st;
    int n = 1;

    for (char c : postfix)
    {
        if (isalnum(c))
            st.push(string(1, c));
        else
        {
            string b = st.top();
            st.pop();
            string a = st.top();
            st.pop();

            string t = "t" + to_string(n++);
            tac.push_back({string(1, c), a, b, t});
            st.push(t);
        }
    }
}

void printTAC()
{
    cout << "TAC" << endl;
    for (auto v : tac)
        cout << v[3] << " = " << v[1] << v[0] << v[2] << endl;
}

void quadruples()
{
    cout << "Quadruples" << endl;
    for (auto v : tac)
    {
        for (string s : v)
            cout << s << " ";
        cout << endl;
    }
}

string ref(string s)
{
    if (s.size() > 1 && s[0] == 't')
        return "(" + to_string(stoi(s.substr(1)) - 1) + ")";
    return s;
}

void triples()
{
    cout << "Triples" << endl;
    for (int i = 0; i < tac.size(); i++)
        cout << i << " " << tac[i][0] << " " << ref(tac[i][1])
             << " " << ref(tac[i][2]) << endl;
}

void indirectTriples()
{
    cout << "Indirect Triples" << endl;
    for (int i = 0; i < tac.size(); i++)
        cout << i << " (" << i << ")" << endl;
}

int main()
{
    input();
    convert();
    generate();
    printTAC();
    quadruples();
    triples();
    indirectTriples();
}
