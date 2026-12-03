#include <bits/stdc++.h>
using namespace std;

vector<string> code;
vector<int> leaders;
vector<vector<string>> blocks;
vector<vector<int>> cfg;

void input()
{
    int n;
    cin >> n;
    cin.ignore();

    code.resize(n);

    for (int i = 0; i < n; i++)
        getline(cin, code[i]);
}

int target(string s)
{
    int p = s.find("goto");
    return stoi(s.substr(p + 4)) - 1;
}

void findLeaders()
{
    leaders.push_back(0);

    for (int i = 0; i < code.size(); i++)
    {
        if (code[i].find("goto") != string::npos)
        {
            leaders.push_back(target(code[i]));

            if (i + 1 < code.size())
                leaders.push_back(i + 1);
        }
    }

    sort(leaders.begin(), leaders.end());

    leaders.erase(unique(leaders.begin(), leaders.end()),
                  leaders.end());
}

void basicBlocks()
{
    blocks.resize(leaders.size());

    for (int i = 0; i < leaders.size(); i++)
    {
        int end = code.size();

        if (i + 1 < leaders.size())
            end = leaders[i + 1];

        for (int j = leaders[i]; j < end; j++)
            blocks[i].push_back(code[j]);
    }
}

void generateCFG()
{
    cfg.resize(blocks.size());

    for (int i = 0; i < blocks.size(); i++)
    {
        string s = blocks[i].back();

        if (s.find("goto") != string::npos)
        {
            int t = target(s);

            int j = find(leaders.begin(), leaders.end(), t) - leaders.begin();

            cfg[i].push_back(j);
        }

        if (s.find("goto") != 0 && i + 1 < blocks.size())
            cfg[i].push_back(i + 1);
    }
}

void display()
{
    cout << "Leaders" << endl;

    for (int x : leaders)
        cout << x + 1 << " ";

    cout << endl
         << "Basic Blocks" << endl;

    for (int i = 0; i < blocks.size(); i++)
    {
        cout << "B" << i + 1 << endl;

        for (string s : blocks[i])
            cout << s << endl;
    }

    cout << "CFG" << endl;

    for (int i = 0; i < cfg.size(); i++)
        for (int j : cfg[i])
            cout << "B" << i + 1 << " -> B" << j + 1 << endl;
}

int main()
{
    input();
    findLeaders();
    basicBlocks();
    generateCFG();
    display();
}
