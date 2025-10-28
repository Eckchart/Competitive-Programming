#include <iostream>
#include <fstream>
#include <cstdio>
#include <string>
#include <stack>
#include <queue>
#include <deque>
#include <cassert>
#include <set>
#include <map>
#include <unordered_set>
#include <unordered_map>
#include <numeric>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <vector>
#include <list>
#include <forward_list>
#include <array>
#include <cstring>
#include <cmath>
#include <tuple>
#include <complex>
#include <bitset>
#include <climits>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
using pld = pair<LD, LD>;
const int SQRT_MAX_NR = 46340;
vector<int> primes = {2};
bitset<SQRT_MAX_NR + 1> is_prime = move(bitset<SQRT_MAX_NR + 1>().set());


void eratosthenes()
{
    is_prime[0] = is_prime[1] = false;

    for (int j = 4; j <= SQRT_MAX_NR; j += 2)
    {
        is_prime[j] = false;
    }

    int i;
    for (i = 3; i * i <= SQRT_MAX_NR; i += 2)
    {
        if (is_prime[i])
        {
            primes.emplace_back(i);
            for (int j = i * i; j <= SQRT_MAX_NR; j += i)
            {
                is_prime[j] = false;
            }
        }
    }

    for (i += !(i % 2); i <= SQRT_MAX_NR; i += 2)
    {
        if (is_prime[i])
        {
            primes.emplace_back(i);
        }
    }
}


int get_fac_pow(int fac, int prime)
{
    LL cur_pow = prime;
    int prime_pow = 0;  // = 2147483616 for n = 2^31 - 1 (so it fits in int type).
    while (cur_pow <= fac)
    {
        prime_pow += fac / cur_pow;
        cur_pow *= prime;
    }
    
    return prime_pow;
}


int main()
{
    eratosthenes();
    
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int n, m;
    while (cin >> n >> m)
    {
        int aux = m;
        bool divides = true;
        for (const int &prime : primes)
        {
            if (prime * prime > m)
            {
                break;
            }

            int cur_pow = 0;
            while (m % prime == 0)
            {
                m /= prime;
                ++cur_pow;
            }
            if (cur_pow > get_fac_pow(n, prime))
            {
                divides = false;
                break;
            }
        }
        if (m > 1 && 1 > get_fac_pow(n, m))
        {
            divides = false;
        }

        m = aux;
        if (divides)
        {
            cout << m << " divides " << n << "!\n";
        }
        else
        {
            cout << m << " does not divide " << n << "!\n";
        }
    }
}
