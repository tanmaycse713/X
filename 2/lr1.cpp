#include <bits/stdc++.h>
using namespace std;

vector<string> g;
vector<vector<string>> I, table;
vector<set<char>> first;
string symbols;

int idx(char c)
{
    return symbols.find(c);
}

void input()
{
    int n;
    cin >> n;
    g.resize(n + 1);

    for (int i = 1; i <= n; i++)
        cin >> g[i];

    g[0] = "Z->";
    g[0] += g[1][0];

    symbols = "$";

    for (string s : g)
        for (char c : s)
            if (c != '-' && c != '>' && symbols.find(c) == string::npos)
                symbols += c;

    first.resize(symbols.size());
}

void findFirst()
{
    bool change = true;

    while (change)
    {
        change = false;

        for (string s : g)
        {
            int a = idx(s[0]), b = idx(s[3]);
            int old = first[a].size();

            if (isupper(s[3]))
            {
                for (char c : first[b])
                    first[a].insert(c);
            }
            else
                first[a].insert(s[3]);

            if (old != first[a].size())
                change = true;
        }
    }
}

vector<string> closure(vector<string> v)
{
    for (int i = 0; i < v.size(); i++)
    {
        string s = v[i];
        int d = s.find('.');
        char b = s[d + 1];

        if (!isupper(b))
            continue;

        set<char> look;

        if (s[d + 2] == ',')
            look.insert(s.back());
        else if (isupper(s[d + 2]))
            look = first[idx(s[d + 2])];
        else
            look.insert(s[d + 2]);

        for (string p : g)
        {
            if (p[0] != b)
                continue;

            for (char c : look)
            {
                string t = p;
                t.insert(3, ".");
                t += ",";
                t += c;

                if (find(v.begin(), v.end(), t) == v.end())
                    v.push_back(t);
            }
        }
    }

    sort(v.begin(), v.end());
    return v;
}

vector<string> GOTO(vector<string> v, char c)
{
    vector<string> t;

    for (string s : v)
    {
        int d = s.find('.');

        if (s[d + 1] == c)
        {
            swap(s[d], s[d + 1]);
            t.push_back(s);
        }
    }

    return closure(t);
}

void canonical()
{
    string s = g[0];
    s.insert(3, ".");
    s += ",$";

    I.push_back(closure({s}));

    for (int i = 0; i < I.size(); i++)
    {
        for (char c : symbols)
        {
            vector<string> t = GOTO(I[i], c);

            if (t.empty())
                continue;

            if (find(I.begin(), I.end(), t) == I.end())
                I.push_back(t);
        }
    }
}

void buildTable()
{
    table.resize(I.size(), vector<string>(symbols.size(), "-"));

    for (int i = 0; i < I.size(); i++)
    {
        for (char c : symbols)
        {
            vector<string> t = GOTO(I[i], c);

            if (t.empty())
                continue;

            int j = find(I.begin(), I.end(), t) - I.begin();

            if (isupper(c))
                table[i][idx(c)] = to_string(j);
            else
                table[i][idx(c)] = "s" + to_string(j);
        }

        for (string s : I[i])
        {
            int d = s.find('.');

            if (s[d + 1] != ',')
                continue;

            char c = s.back();

            s.erase(d, 1);
            s = s.substr(0, s.size() - 2);

            int p = find(g.begin(), g.end(), s) - g.begin();

            if (p == 0)
                table[i][idx('$')] = "acc";
            else
                table[i][idx(c)] = "r" + to_string(p);
        }
    }
}

void display()
{
    for (int i = 0; i < I.size(); i++)
    {
        cout << "I" << i << endl;

        for (string s : I[i])
            cout << s << endl;
    }

    cout << "ACTION/GOTO" << endl;
    cout << "State ";

    for (char c : symbols)
        cout << c << " ";

    cout << endl;

    for (int i = 0; i < table.size(); i++)
    {
        cout << i << " ";

        for (string s : table[i])
            cout << s << " ";

        cout << endl;
    }
}

void parse()
{
    string s;
    cin >> s;
    s += '$';

    stack<int> st;
    st.push(0);

    int i = 0;

    while (true)
    {
        int j = idx(s[i]);

        if (j == -1 || isupper(s[i]))
        {
            cout << "Rejected" << endl;
            return;
        }

        string a = table[st.top()][j];

        if (a == "acc")
        {
            cout << "Accepted" << endl;
            return;
        }

        if (a == "-")
        {
            cout << "Rejected" << endl;
            return;
        }

        int n = stoi(a.substr(1));

        if (a[0] == 's')
        {
            st.push(n);
            i++;
        }
        else
        {
            int len = g[n].size() - 3;

            while (len--)
                st.pop();

            st.push(stoi(table[st.top()][idx(g[n][0])]));
        }
    }
}

int main()
{
    input();
    findFirst();
    canonical();
    buildTable();
    display();
    parse();
}
