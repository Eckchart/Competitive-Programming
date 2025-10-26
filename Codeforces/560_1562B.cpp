#include "bits/stdc++.h"
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pll = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;
// #define LOCAL


int main()
{
#ifdef LOCAL
    ifstream cin("input.txt");
    ofstream cout("output2.txt");
#endif
    cin.tie(0)->sync_with_stdio(0);

    int t;
    cin >> t;
    while (t--)
    {
        int k;
        string n;
        cin >> k >> n;

        int occ[10]{};
        for (const char dig : n)
        {
            ++occ[dig - '0'];
        }

        auto is_prime = [](const int nr) -> bool
        {
            if (nr == 1)
            {
                return false;
            }
            for (int i = 2; i * i <= nr; ++i)
            {
                if (nr % i == 0)
                {
                    return false;
                }
            }
            return true;
        };

        bool found_sol{false};
        for (int dig = 1; dig < 10 && !found_sol; ++dig)
        {
            if (!is_prime(dig) && occ[dig])
            {
                cout << "1\n" << dig << "\n";
                found_sol = true;
            }
        }
        for (int dig = 1; dig < 10 && !found_sol; ++dig)
        {
            if (is_prime(dig) && occ[dig] > 1)
            {
                cout << "2\n" << 11 * dig << "\n";
                found_sol = true;
            }
        }

        int cur_nr{};
        auto back = [&](auto &self, const int idx, const int cur_nr_digs, const int arr_size, const int req_nr_digs) -> void
        {
            if (idx == arr_size)
            {
                if (cur_nr_digs ^ req_nr_digs)
                {
                    return;
                }
                if (!is_prime(cur_nr))
                {
                    cout << cur_nr_digs << "\n" << cur_nr << "\n";
                    found_sol = true;
                }
                return;
            }

            // Take.
            cur_nr = cur_nr * 10 + n[idx] - '0';
            self(self, idx + 1, cur_nr_digs + 1, arr_size, req_nr_digs);
            if (found_sol)
            {
                return;
            }
            cur_nr /= 10;

            // Don't take.
            self(self, idx + 1, cur_nr_digs, arr_size, req_nr_digs);
            if (found_sol)
            {
                return;
            }
        };

        for (int req_nr_digs = 2; req_nr_digs <= k && !found_sol; ++req_nr_digs)
        {
            back(back, 0, 0, k, req_nr_digs);
        }
    }
}
