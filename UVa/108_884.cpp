#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pl = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;
const int MAX_N = 1e6;
bitset<MAX_N + 1> is_prime(move(bitset<MAX_N + 1>{}.set()));
vector<int> primes{2};
int query_ans[MAX_N + 1];


void eratosthenes()
{
    is_prime[0] = is_prime[1] = false;
    
    for (int j = 4; j <= MAX_N; j += 2)
    {
        is_prime[j] = false;
    }

    int i = 3;
    for (; i * i <= MAX_N; i += 2)
    {
        if (is_prime[i])
        {
            primes.emplace_back(i);
            for (int j = i * i; j <= MAX_N; j += i)
            {
                is_prime[j] = false;
            }
        }
    }

    for (i += !(i & 1); i <= MAX_N; i += 2)
    {
        if (is_prime[i])
        {
            primes.emplace_back(i);
        }
    }
}


int solve_cur_nr(int nr)
{
    int cur_ans = 0;
    for (const int prime : primes)
    {
        if (prime * prime > nr)
        {
            break;
        }

        int cur_exp = 0;
        while (nr % prime == 0)
        {
            nr /= prime;
            ++cur_exp;
        }
        cur_ans += cur_exp;
    }
    cur_ans += nr > 1;

    return cur_ans;
}


void precalc_queries()
{
    for (int n = 2; n <= MAX_N; ++n)
    {
        query_ans[n] = solve_cur_nr(n) + query_ans[n - 1];
    }
}


int main()
{
    eratosthenes();
    precalc_queries();
    
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n;
    while (cin >> n)
    {
        cout << query_ans[n] << "\n";
    }
}
