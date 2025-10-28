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
#ifdef LOCAL
ifstream cin("input.txt");
ofstream cout("output2.txt");
#else
ifstream cin("okcpp.in");
ofstream cout("okcpp.out");
#endif


int main()
{
    int C;
    ::cin >> C;

    auto can_have_sol = [&](array<int, 10> freqs, int rem_digs_to_append, const int K, const int P) -> bool
    {
        for ( ; rem_digs_to_append--; ++(*min_element(begin(freqs), end(freqs))))
            ;
        sort(begin(freqs), end(freqs), greater<int>());
        if (freqs[P - 1] == 0)
        {
            return false;
        }
        return accumulate(begin(freqs), begin(freqs) + P - 1, 0) < K;
    };

    if (C == 1)
    {
        int K, P;
        ll A, B;
        ::cin >> K >> P >> A >> B;

        int ans{};
        for (ll nr = A; nr <= B; ++nr)
        {
            array<int, 10> freqs{};
            ll aux{nr};
            do
            {
                ++freqs[aux % 10];
            } while (aux /= 10);
            ans += can_have_sol(freqs, 0, K, P);
        }
        ::cout << ans;
    }
    else
    {
        int K, P;
        ll N;
        ::cin >> K >> P >> N;

        ll aux{N};
        int nr_digs{};
        array<int, 10> freqs{};
        do
        {
            ++nr_digs;
            ++freqs[aux % 10];
        } while (aux /= 10);
        if (can_have_sol(freqs, 0, K, P))
        {
            ::cout << N;
            return 0;
        }
        int rem_digs_to_append{nr_digs};
        for (int i = nr_digs - 1; ~i; --i)
        {
            int cur_dig{N % 10};
            N /= 10;
            for (--freqs[cur_dig++]; cur_dig < 10; ++cur_dig)
            {
                ++freqs[cur_dig];
                if (can_have_sol(freqs, nr_digs - i - 1, K, P))
                {
                    N = N * 10 + cur_dig;
                    rem_digs_to_append = nr_digs - i - 1;
                    goto quack;
                }
                --freqs[cur_dig];
            }
        }
        N = 1;
        freqs[1] = 1;
    quack:
        // Build the solution (O(log10(N)^3)...).
        while (rem_digs_to_append--)
        {
            for (int cand_dig{}; cand_dig < 10; ++cand_dig)
            {
                ++freqs[cand_dig];
                if (can_have_sol(freqs, rem_digs_to_append, K, P))
                {
                    N = N * 10 + cand_dig;
                    break;
                }
                --freqs[cand_dig];
            }
        }
        ::cout << N;
    }
}

// Another solution:
/*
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
#ifdef LOCAL
ifstream cin("input.txt");
ofstream cout("output2.txt");
#else
ifstream cin("okcpp.in");
ofstream cout("okcpp.out");
#endif


bool can_have_sol(array<int, 10> freqs, int rem_digs_to_append, const int K, const int P)
{
    for ( ; rem_digs_to_append--; ++(*min_element(begin(freqs), end(freqs))))
        ;
    sort(begin(freqs), end(freqs), greater<int>());
    if (freqs[P - 1] == 0)
    {
        return false;
    }
    return accumulate(begin(freqs), begin(freqs) + P - 1, 0) < K;
}


ll ans;
void solve(const ll nr, array<int, 10> &freqs, const int last_dig, const int rem_digs, const int K, const int P)
{
    if (!can_have_sol(freqs, rem_digs, K, P))
    {
        return;
    }
    if (rem_digs == 0)
    {
        ans = nr;
        return;
    }
    // Works even without the 'last_dig' "optimisation" thing
    // (execution times between doing / not doing the optimisation are basically identical).
    for (int cur_dig = 0; cur_dig < 10; ++cur_dig)
    {
        ++freqs[cur_dig];
        solve(nr * 10 + cur_dig, freqs, cur_dig, rem_digs - 1, K, P);
        if (ans)
        {
            return;
        }
        --freqs[cur_dig];
    }
}


int main()
{
    int C;
    ::cin >> C;

    if (C == 1)
    {
        int K, P;
        ll A, B;
        ::cin >> K >> P >> A >> B;

        int ans{};
        for (ll nr = A; nr <= B; ++nr)
        {
            array<int, 10> freqs{};
            ll aux{nr};
            do
            {
                ++freqs[aux % 10];
            } while (aux /= 10);
            ans += can_have_sol(freqs, 0, K, P);
        }
        ::cout << ans;
    }
    else
    {
        int K, P;
        ll N;
        ::cin >> K >> P >> N;

        array<int, 10> freqs{};
        ll aux{N};
        int nr_digs{};
        do
        {
            ++nr_digs;
            ++freqs[aux % 10];
        } while (aux /= 10);
        if (can_have_sol(freqs, 0, K, P))
        {
            ::cout << N;
            return 0;
        }
        for (int i = nr_digs - 1; ~i; --i)
        {
            int cur_dig{N % 10};
            N /= 10;
            for (--freqs[cur_dig++]; cur_dig < 10; ++cur_dig)
            {
                ++freqs[cur_dig];
                solve(N * 10 + cur_dig, freqs, 0, nr_digs - i - 1, K, P);
                if (ans)
                {
                    ::cout << ans;
                    return 0;
                }
                --freqs[cur_dig];
            }
        }
        freqs[1] = 1;
        solve(1, freqs, 0, nr_digs, K, P);
        ::cout << ans;
    }
}
*/
