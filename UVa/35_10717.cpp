#include <iostream>
#include <algorithm>
#include <vector>
#include <climits>
#include <cmath>
using namespace std;
using ULL = unsigned long long;
using LL = long long;
using pii = pair<int, int>;


LL lcm(LL a, LL b)
{
    LL prod = a * b;
    
    while (b)
    {
        int aux = b;
        b = a % b;
        a = aux;
    }

    return prod / a;
}


LL get_range_lcm(const initializer_list<LL> &nrs)
{
    LL res_lcm = 1;
    for (const LL &nr : nrs)
    {
        res_lcm = lcm(res_lcm, nr);
    }
    return res_lcm;
}


int main()
{
    cin.sync_with_stdio(0);

    int n, t;
    while (cin >> n >> t && (n != 0 || t != 0))
    {
        vector<LL> nrs;
        for (int i = 0; i < n; ++i)
        {
            LL nr;
            cin >> nr;

            nrs.emplace_back(nr);
        }

        while (t--)
        {
            LL max_res = 0, min_res = LLONG_MAX;
            LL table_height;
            cin >> table_height;

            for (int w = 0; w + 3 < n; ++w)
            {
                for (int x = w + 1; x + 2 < n; ++x)
                {
                    for (int y = x + 1; y + 1 < n; ++y)
                    {
                        for (int z = y + 1; z < n; ++z)
                        {
                            LL cur_lcm = get_range_lcm({nrs[w], nrs[x], nrs[y], nrs[z]});
                            max_res = max(max_res, cur_lcm * (table_height / cur_lcm));
                            min_res = min(min_res, LL(cur_lcm * ceil((double)table_height / cur_lcm)));
                        }
                    }
                }
            }

            cout << max_res << " " << min_res << "\n";
        }
    }
}
