#include <iostream>
#include <algorithm>
#include <cstring>
#include <string>
#include <vector>
using namespace std;
vector<char> digits;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    string str;
    cin >> str;

    for (const char chr : str)
    {
        if (isdigit(chr))
        {
            digits.emplace_back(chr);
        }
    }

    sort(begin(digits), end(digits));

    for (int i = 0; i < digits.size() - 1; ++i)
    {
        cout << digits[i] << "+";
    }
    cout << digits[digits.size() - 1];
}