#include <iostream>
#include <vector>
using namespace std;


inline bool cond(const short &a, const short &b, const short &c)
{
    return b > a && b > c;
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    short n, k;
    cin >> n >> k;
    vector<short> nrs = {0}, res_nrs(2 * n + 2);

    for (short i = 1; i <= 2 * n + 1; ++i)
    {
        short nr;
        cin >> nr;
        
        nrs.emplace_back(nr);
        res_nrs[i] = nr;
    }

    for (short i = 2; i <= 2 * n; ++i)
    {
        if (i % 2 == 0 && cond(nrs[i - 1], nrs[i] - 1, nrs[i + 1]))
        {
            --res_nrs[i];
            if (--k == 0)
            {
                break;
            }
        }
    }

    for (int i = 1; i <= 2 * n + 1; ++i)
    {
        cout << res_nrs[i] << " ";
    }
}