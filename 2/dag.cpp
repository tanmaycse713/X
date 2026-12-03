#include <bits/stdc++.h>
using namespace std;

vector<string> code, optimized;
vector<vector<string>> dag;
vector<string> var;
vector<int> node;

void input()
{
    int n;
    cin >> n;
    code.resize(n);

    for (int i = 0; i < n; i++)
        cin >> code[i];
}

int getNode(string s)
{
    for (int i = 0; i < var.size(); i++)
        if (var[i] == s)
            return node[i];

    dag.push_back({s, "-", "-"});
    var.push_back(s);
    node.push_back(dag.size() - 1);

    return dag.size() - 1;
}

void update(string s, int n)
{
    for (int i = 0; i < var.size(); i++)
    {
        if (var[i] == s)
        {
            node[i] = n;
            return;
        }
    }

    var.push_back(s);
    node.push_back(n);
}

string findVar(int n)
{
    for (int i = 0; i < var.size(); i++)
        if (node[i] == n)
            return var[i];

    return "";
}

void buildDAG()
{
    for (string s : code)
    {
        string result = s.substr(0, 1);
        string a = s.substr(2, 1);

        int x = getNode(a);

        if (s.size() == 3)
        {
            update(result, x);
            optimized.push_back(s);
            continue;
        }

        string op = s.substr(3, 1);
        string b = s.substr(4, 1);

        int y = getNode(b);

        vector<string> v = {op, to_string(x), to_string(y)};

        int k = find(dag.begin(), dag.end(), v) - dag.begin();

        if (k == dag.size())
        {
            dag.push_back(v);
            optimized.push_back(s);
        }
        else
        {
            string t = findVar(k);

            if (t == "")
                optimized.push_back(s);
            else if (t != result)
                optimized.push_back(result + "=" + t);
        }

        update(result, k);
    }
}

void display()
{
    cout << "DAG" << endl;

    for (int i = 0; i < dag.size(); i++)
    {
        cout << i << " ";
        for (string s : dag[i])
            cout << s << " ";

        cout << endl;
    }

    cout << "Optimized Code" << endl;

    for (string s : optimized)
        cout << s << endl;

    cout << "Original Instructions " << code.size() << endl;
    cout << "Optimized Instructions " << optimized.size() << endl;
    cout << "Reduced Instructions "
         << code.size() - optimized.size() << endl;
}

int main()
{
    input();
    buildDAG();
    display();
}
