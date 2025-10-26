#include <iostream>
#include <bitset>
#include <vector>
using namespace std;


int main()
{
    cin.sync_with_stdio(0);

    short p, q, l, r;
    cin >> p >> q >> l >> r;
    bitset<2001> lil_z;
    vector<pair<short, short>> lil_x;
    
    for (short i = 0; i < p; ++i)
    {
        short a, b;
        cin >> a >> b;

        for (short j = a; j <= b; ++j)
        {
            lil_z[j] = 1;
        }
    }

    for (short i = 0; i < q; ++i)
    {
        short c, d;
        cin >> c >> d;

        lil_x.push_back({c, d});
    }

    short nr_moments = 0;
    bool ok = false;
    for (short shift = l; shift <= r; ++shift)
    {
        for (const auto &seg : lil_x)
        {
            for (short online_time = seg.first + shift; online_time <= seg.second + shift; ++online_time)
            {
                if (lil_z[online_time])
                {
                    ++nr_moments;
                    ok = true;
                    break;
                }
            }
            if (ok)
            {
                ok = false;
                break;
            }
        }
    }

    cout << nr_moments;
}
