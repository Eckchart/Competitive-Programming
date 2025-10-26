#include <iostream>
#include <vector>
using namespace std;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    short n, a;
    cin >> n >> a;
    vector<short> nrs(n + 1);

    for (short i = 1; i <= n; ++i)
    {
        cin >> nrs[i];
    }

    short res = nrs[a];
    // It's actually really important you don't use abs() in the conditions!
    for (short cur_dist = 1; a - cur_dist >= 1 || a + cur_dist <= n; ++cur_dist)
    {
        if (a - cur_dist > 0 && a + cur_dist <= n)
        {
            res += 2 * (nrs[a - cur_dist] == 1 && nrs[a + cur_dist] == 1);
        }
        else if (a - cur_dist > 0)
        {
            res += nrs[a - cur_dist];
        }
        else if (a + cur_dist <= n)
        {
            res += nrs[a + cur_dist];
        }
    }

    cout << res;
}