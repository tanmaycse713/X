#include <bits/stdc++.h>
using namespace std;

vector<string> g;
string nt, t;
vector<set<char>> first, follow;
vector<vector<string>> table;

char newSymbol()
{
    for (char c = 'A'; c <= 'Z'; c++)
        if (nt.find(c) == string::npos)
        {
            nt += c;
            return c;
        }
    return 0;
}

void input()
{
    int n;
    cin >> n;

    g.resize(n);

    for (string &s : g)
    {
        cin >> s;

        if (nt.find(s[0]) == string::npos)
            nt += s[0];
    }
}

void removeLeftRecursion()
{
    string temp = nt;

    for (char a : temp)
    {
        vector<string> alpha, beta, v;

        for (string s : g)
        {
            if (s[0] != a)
                v.push_back(s);
            else if (s[3] == a)
                alpha.push_back(s.substr(4));
            else
                beta.push_back(s.substr(3));
        }

        if (alpha.empty())
            continue;

        char b = newSymbol();

        for (string s : beta)
        {
            if (s == "#")
                s = "";
            v.push_back(string(1, a) + "->" + s + b);
        }

        for (string s : alpha)
            v.push_back(string(1, b) + "->" + s + b);

        v.push_back(string(1, b) + "->#");
        g = v;
    }
}

void leftFactoring()
{
    bool change = true;

    while (change)
    {
        change = false;

        for (int i = 0; i < g.size() && !change; i++)
        {
            for (int j = i + 1; j < g.size(); j++)
            {
                if (g[i][0] != g[j][0])
                    continue;

                int k = 3;

                while (k < g[i].size() && k < g[j].size() && g[i][k] == g[j][k])
                    k++;

                if (k == 3)
                    continue;

                char a = newSymbol();
                string x = g[i].substr(k);
                string y = g[j].substr(k);

                g[i] = g[i].substr(0, k) + a;
                g[j] = string(1, a) + "->" + (x.empty() ? "#" : x);
                g.push_back(string(1, a) + "->" + (y.empty() ? "#" : y));

                change = true;
                break;
            }
        }
    }
}

set<char> getFirst(string s)
{
    set<char> ans;

    for (char c : s)
    {
        if (!isupper(c))
        {
            ans.insert(c);
            return ans;
        }

        set<char> f = first[nt.find(c)];

        for (char x : f)
            if (x != '#')
                ans.insert(x);

        if (!f.count('#'))
            return ans;
    }

    ans.insert('#');
    return ans;
}

void findFirst()
{
    first.resize(nt.size());
    bool change = true;

    while (change)
    {
        change = false;

        for (string s : g)
        {
            int i = nt.find(s[0]);
            int old = first[i].size();

            for (char c : getFirst(s.substr(3)))
                first[i].insert(c);

            if (old != first[i].size())
                change = true;
        }
    }
}

void findFollow()
{
    follow.resize(nt.size());
    follow[0].insert('$');

    bool change = true;

    while (change)
    {
        change = false;

        for (string s : g)
        {
            for (int j = 3; j < s.size(); j++)
            {
                if (!isupper(s[j]))
                    continue;

                int i = nt.find(s[j]);
                int old = follow[i].size();

                set<char> f = getFirst(s.substr(j + 1));

                for (char c : f)
                    if (c != '#')
                        follow[i].insert(c);

                if (f.count('#'))
                    for (char c : follow[nt.find(s[0])])
                        follow[i].insert(c);

                if (old != follow[i].size())
                    change = true;
            }
        }
    }
}

void buildTable()
{
    t = "$";

    for (string s : g)
        for (int j = 3; j < s.size(); j++)
            if (!isupper(s[j]) && s[j] != '#' && t.find(s[j]) == string::npos)
                t += s[j];

    table.resize(nt.size(), vector<string>(t.size(), "-"));

    for (string s : g)
    {
        int i = nt.find(s[0]);
        set<char> f = getFirst(s.substr(3));

        if (f.count('#'))
        {
            f.erase('#');
            for (char c : follow[i])
                f.insert(c);
        }

        for (char c : f)
            table[i][t.find(c)] = s;
    }
}

void display()
{
    cout << "Modified Grammar" << endl;

    for (string s : g)
        cout << s << endl;

    cout << "Parsing Table" << endl;

    for (char c : t)
        cout << c << " ";
    cout << endl;

    for (int i = 0; i < nt.size(); i++)
    {
        cout << nt[i] << " ";

        for (string s : table[i])
            cout << s << " ";

        cout << endl;
    }
}

void parse()
{
    string s, st = "$";
    cin >> s;

    s += '$';
    st += nt[0];

    int i = 0;

    while (!st.empty())
    {
        cout << st << " " << s.substr(i) << endl;

        char a = st.back();
        char b = s[i];

        if (a == '$' && b == '$')
        {
            cout << "Accepted" << endl;
            return;
        }

        if (a == b)
        {
            st.pop_back();
            i++;
        }
        else if (isupper(a) && t.find(b) != string::npos)
        {
            string p = table[nt.find(a)][t.find(b)];

            if (p == "-")
                break;

            st.pop_back();
            p = p.substr(3);

            if (p != "#")
            {
                reverse(p.begin(), p.end());
                st += p;
            }
        }
        else
            break;
    }

    cout << "Rejected" << endl;
}

int main()
{
    input();
    removeLeftRecursion();
    leftFactoring();
    findFirst();
    findFollow();
    buildTable();
    display();
    parse();
}
