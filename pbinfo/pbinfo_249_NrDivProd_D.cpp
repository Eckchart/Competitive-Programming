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
#ifdef LOCAL
ifstream cin("input.txt");
ofstream cout("output2.txt");
#else
ifstream cin("nrdivprod.in");
ofstream cout("nrdivprod.out");
#endif
#define cin ::cin
#define cout ::cout
const int M = 1e9 + 7, MAX_NR = 1e6, MAX_ENR = 997;  // 997 = biggest prime number <= sqrt(10^6) = 10^3.


class InParser
{
private:
    FILE *fin;
    char *buff;
    int sp;

    char read_ch()
    {
        ++sp;
        if (sp == 4096)
        {
            sp = 0;
            fread(buff, 1, 4096, fin);
        }
        return buff[sp];
    }

public:
    InParser(const char *nume)
    {
        fin = fopen(nume, "r");
        buff = new char[4096]();
        sp = 4095;
    }

    InParser &operator>>(int &n)
    {
        char c;
        while (!isdigit(c = read_ch()) && c != '-')
            ;
        int sgn = 1;
        if (c == '-')
        {
            n = 0;
            sgn = -1;
        }
        else
        {
            n = c - '0';
        }
        while (isdigit(c = read_ch()))
        {
            n = 10 * n + c - '0';
        }
        n *= sgn;
        return *this;
    }

    InParser &operator>>(long long &n)
    {
        char c;
        n = 0;
        while (!isdigit(c = read_ch()) && c != '-')
            ;
        long long sgn = 1;
        if (c == '-')
        {
            n = 0;
            sgn = -1;
        }
        else
        {
            n = c - '0';
        }
        while (isdigit(c = read_ch()))
        {
            n = 10 * n + c - '0';
        }
        n *= sgn;
        return *this;
    }
};


int main()
{
    auto is_prime = move(bitset<MAX_ENR + 1>{}.set());
    is_prime[0] = is_prime[1] = false;
    vector<int> primes{2};
    primes.reserve(150);
    for (int j = 4; j * j <= MAX_ENR; j += 2)
    {
        is_prime[j] = false;
    }
    int i;
    for (i = 3; i * i <= MAX_ENR; i += 2)
    {
        if (is_prime[i])
        {
            primes.emplace_back(i);
            for (int j = i * i; j <= MAX_ENR; j += i)
            {
                is_prime[j] = false;
            }
        }
    }
    for (i += !(i & 1); i <= MAX_ENR; i += 2)
    {
        if (is_prime[i])
        {
            primes.emplace_back(i);
        }
    }

    InParser fin("nrdivprod.in");
    int n;
    fin >> n;
    // Doesn't compile locally cuz this exceeds local max. stack size of 1MB, but it's fine
    // bcz the problem's max. stack size is 32MB.
    array<int, MAX_NR + 1> exps{};
    while (n--)
    {
        static int nr;
        fin >> nr;
        for (const int prime : primes)
        {
            if (prime * prime > nr)
            {
                break;
            }
            int cur_exp{};
            while (nr % prime == 0)
            {
                ++cur_exp;
                nr /= prime;
            }
            if (cur_exp)
            {
                exps[prime] += cur_exp;
            }
        }
        if (nr > 1)
        {
            ++exps[nr];
        }
    }
    ll res{1};
    for (const int prime : primes)
    {
        if (exps[prime])
        {
            res = (res * (exps[prime] + 1)) % M;
        }
    }
    for (int nr = 1001; nr <= MAX_NR; nr += 2)
    {
        if (exps[nr])
        {
            res = (res * (exps[nr] + 1)) % M;
        }
    }
    cout << res;
}


// This should be the solution,,,
