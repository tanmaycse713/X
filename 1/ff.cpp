#include <bits/stdc++.h>
using namespace std;

vector<string> g;
string nt;
vector<set<char>> first, follow;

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

    first.resize(nt.size());
    follow.resize(nt.size());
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
                {
                    for (char c : follow[nt.find(s[0])])
                        follow[i].insert(c);
                }

                if (old != follow[i].size())
                    change = true;
            }
        }
    }
}

void display()
{
    for (int i = 0; i < nt.size(); i++)
    {
        cout << "FIRST(" << nt[i] << ") = ";
        for (char c : first[i])
            cout << c << " ";
        cout << endl;
        cout << "FOLLOW(" << nt[i] << ") = ";

        for (char c : follow[i])
            cout << c << " ";

        cout << endl;
    }
}

int main()
{
    input();
    findFirst();
    findFollow();
    display();
}
