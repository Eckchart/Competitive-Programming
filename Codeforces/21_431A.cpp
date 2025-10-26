#include <iostream>
#include <unordered_map>
#include <string>
using namespace std;
unordered_map<int, int> val;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    for (int i = 1; i <= 4; ++i)
    {
        cin >> val[i];
    }
    string str;
    int res = 0;
    cin >> str;
    for (const char chr : str)
    {
        res += val[chr - '0'];
    }
    cout << res;
}