#include <bits/stdc++.h>
using namespace std;
char table[6][6] = {
    // +    -    *    /    i    $
    {'>', '>', '<', '<', '<', '>'}, // +
    {'>', '>', '<', '<', '<', '>'}, // -
    {'>', '>', '>', '>', '<', '>'}, // *
    {'>', '>', '>', '>', '<', '>'}, // /
    {'>', '>', '>', '>', 'e', '>'}, // i
    {'<', '<', '<', '<', '<', 'A'}  // $
};

int getIndex(char c)
{
    switch (c)
    {
    case '+':
        return 0;
    case '-':
        return 1;
    case '*':
        return 2;
    case '/':
        return 3;
    case 'i':
        return 4;
    case '$':
        return 5;
    default:
        return -1;
    }
}

void printTable()
{
    cout << "Operator Precedence Table:\n";
    cout << "   +  -  *  /  i  $" << endl;
    vector<char> symbols = {'+', '-', '*', '/', 'i', '$'};

    for (int i = 0; i < 6; i++)
    {
        cout << symbols[i] << "  ";
        for (int j = 0; j < 6; j++)
        {
            cout << table[i][j] << "  ";
        }
        cout << endl;
    }
}

int main()
{
    string input;
    cin >> input;
    input += '$';
    string stack = "$";

    printTable();

    cout << "Parsing Steps:" << endl;
    cout << "Stack \t\t Input \t\t Action" << endl;

    int i = 0;
    while (i < input.length())
    {
        char top = stack.back();
        char current = input[i];

        cout << stack << "\t\t" << input.substr(i) << "\t\t";

        int row = getIndex(top);
        int col = getIndex(current);

        if (row == -1 || col == -1)
        {
            cout << "Reject" << endl;
            break;
        }

        char r = table[row][col];

        if (r == '<' || r == '=')
        {
            stack += current;
            i++;
            cout << "Shift" << endl;
        }
        else if (r == '>')
        {
            stack.pop_back();
            cout << "Reduce" << endl;
        }
        else if (r == 'A')
        {
            cout << "Accept" << endl;
            break;
        }
        else
        {
            cout << "Reject" << endl;
            break;
        }
    }

    return 0;
}