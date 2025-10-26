#include <iostream>
#include <algorithm>
#include <string>
using namespace std;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    string str, str2, res;
    int cnt1 = 0, cnt2 = 0;
    cin >> str >> str2;
    int cnt3 = str2.size();
    
    int i;
    for (i = 0; str[i] != '|'; ++i)
    {
        ++cnt1;
    }
    for (++i; i < str.size(); ++i)
    {
        ++cnt2;
    }

    cnt3 -= abs(cnt1 - cnt2);
    if (cnt3 < 0 || cnt3 % 2)
    {
        cout << "Impossible";
        return 0;
    }

    if (cnt1 < cnt2)
    {
        res = str2.substr(0, cnt2 - cnt1) + str;
    }
    else
    {
        res = str + str2.substr(0, cnt1 - cnt2);
    }

    short alternate = 0;
    for (int i = abs(cnt2 - cnt1); i < str2.size(); ++i)
    {
        if (alternate = ((alternate + 1) % 2))
        {
            res = str2[i] + res;
        }
        else
        {
            res += str2[i];
        }
    }

    cout << res;
}
