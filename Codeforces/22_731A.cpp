#include <iostream>
#include <string>
#include <algorithm>
using namespace std;
int sigma = 26, res;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    string str;
    cin >> str;
    str = "a" + str;

    for (int i = 0; i < str.size() - 1; ++i)
    {
        int abs_len = abs(str[i] - str[i + 1]);
        res += min(abs_len, sigma - abs_len);
    }
    
    cout << res;
}
