#include "bits/stdc++.h"
#include <cassert>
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

    auto can_have_sol = [](array<int, 10> freqs, const int k) -> bool
    {
        if (k == 10)
        {
            return true;
        }
        sort(begin(freqs), end(freqs), greater<int>());
        return !freqs[k];
    };

    int t;
    cin >> t;
    while (t--)
    {
        int n, k;
        cin >> n >> k;

        int aux{n}, nr_digs{};
        array<int, 10> freqs{};
        do
        {
            ++nr_digs;
            ++freqs[aux % 10];
        } while (aux /= 10);
        if (can_have_sol(freqs, k))
        {
            cout << n << "\n";
            continue;
        }
        int rem_digs_to_append{nr_digs};
        for (int i = nr_digs - 1; ~i; --i)
        {
            int cur_dig{n % 10};
            n /= 10;
            for (--freqs[cur_dig++]; cur_dig < 10; ++cur_dig)
            {
                ++freqs[cur_dig];
                if (can_have_sol(freqs, k))
                {
                    n = n * 10 + cur_dig;
                    rem_digs_to_append = nr_digs - i - 1;
                    goto quack;
                }
                --freqs[cur_dig];
            }
        }
    quack:
        while (rem_digs_to_append--)
        {
            for (int cand_dig{}; cand_dig < 10; ++cand_dig)
            {
                ++freqs[cand_dig];
                if (can_have_sol(freqs, k))
                {
                    n = n * 10 + cand_dig;
                    break;
                }
                --freqs[cand_dig];
            }
        }
        cout << n << "\n";
    }
}


// Note: this solves both F1 and F2.
