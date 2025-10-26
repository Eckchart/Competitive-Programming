#include <iostream>
#include <algorithm>
#include <string>
using namespace std;
using ULL = unsigned long long;
using LL = long long;
using pii = pair<int, int>;
int cnt[10];


int main()
{
    cin.sync_with_stdio(0);

    int n;
    cin >> n;

    string a;
    cin >> a;

    for (const char &digit : a)
    {
        if (digit > '1')
        {
            ++cnt[digit - '0'];
        }
    }

    string res;
    for (int digit = 2; digit <= 9; ++digit)
    {
        while (cnt[digit]--)
        {
            switch (digit)
            {
            case 4:
                res += "322";
                break;
            case 6:
                res += "35";
                break;
            case 8:
                res += "2227";
                break;
            case 9:
                res += "2337";
                break;
            
            default:
                res += digit + '0';
            }
        }
    }
    sort(begin(res), end(res), greater<int>());

    cout << res;
}