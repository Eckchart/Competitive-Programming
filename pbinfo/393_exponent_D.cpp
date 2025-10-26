#include <fstream>
#include <iostream>
#include <climits>
#include <algorithm>
#include <bitset>
#include <vector>
using namespace std;
const int MAX_NR = 1e6;
bitset<MAX_NR> is_prime;
vector<int> fac_pow(MAX_NR);
vector<pair<int, int>> pows_nr;
int res_exp = SHRT_MAX;


void eratosthenes()
{
    is_prime[0] = is_prime[1] = 1;

    for (int j = 4; j <= MAX_NR; j += 2)
    {
        is_prime[j] = 1;
    }

    for (int i = 3; i * i <= MAX_NR; i += 2)
    {
        if (is_prime[i] == 0)
        {
            for (int j = i * i; j <= MAX_NR; j += i)
            {
                is_prime[j] = 1;
            }
        }
    }
}


void get_pows_fac(const int &n)
{
    int cur_pow = 2;
    while (cur_pow <= n)
    {
        fac_pow[2] += n / cur_pow;
        cur_pow *= 2;
    }

    for (int cand_prime = 3; cand_prime <= n; cand_prime += 2)
    {
        if (is_prime[cand_prime] == 0)
        {
            cur_pow = cand_prime;
            while (cur_pow <= n)
            {
                fac_pow[cand_prime] += n / cur_pow;
                cur_pow *= cand_prime;
            }
        }
    }
}


void get_pows_nr(int &a)
{
    if (a % 2 == 0)
    {
        pows_nr.push_back({2, 0});
        while (a % 2 == 0)
        {
            a /= 2;
            ++pows_nr.back().second;
        }
    }

    for (int prime_fac = 3; prime_fac * prime_fac <= a; prime_fac += 2)
    {
        if (a % prime_fac == 0)
        {
            pows_nr.push_back({prime_fac, 0});
            while (a % prime_fac == 0)
            {
                a /= prime_fac;
                ++pows_nr.back().second;
            }
        }
    }

    if (a > 1)
    {
        pows_nr.push_back({a, 1});
    }
}


void solve()
{
    for (const auto &prime_pow : pows_nr)
    {
        res_exp = min(res_exp, int(fac_pow[prime_pow.first] / prime_pow.second));
    }
}


int main()
{
    ifstream fin("exponent.in");

    int n, a;
    fin >> n >> a;
    get_pows_fac(n);
    get_pows_nr(a);

    solve();

    ofstream fout("exponent.out");

    fout << res_exp;
}


// ID: #1474.