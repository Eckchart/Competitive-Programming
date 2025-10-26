#include <iostream>
#include <fstream>
#include <cstdio>
#include <string>
#include <stack>
#include <queue>
#include <random>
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
const int MAX_NR = 15e6, SQRT_MAX_NR = 3872;  // = sqrt(1.5 * 10^7)
bitset<SQRT_MAX_NR + 1> is_prime = move(bitset<SQRT_MAX_NR + 1>().set());
vector<int> primes{2};
int occ[MAX_NR + 1];


void eratosthenes()
{
    is_prime[0] = is_prime[1] = 0;
    for (int j = 4; j <= SQRT_MAX_NR; j += 2)
    {
        is_prime[j] = 0;
    }

    int i;
    for (i = 3; i * i <= SQRT_MAX_NR; i += 2)
    {
        if (is_prime[i])
        {
            primes.emplace_back(i);
            for (int j = i * i; j <= SQRT_MAX_NR; j += i)
            {
                is_prime[j] = 0;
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


int gcd(int a, int b)
{
    while (b)
    {
        int aux = b;
        b = a % b;
        a = aux;
    }
    return a;
}


void prime_fac(int nr)
{
    for (const int &prime : primes)
    {
        if (prime * prime > nr)
        {
            break;
        }

        bool divides = 0;
        while (nr % prime == 0)
        {
            nr /= prime;
            divides |= 1;
        }
        occ[prime] += divides;
    }

    if (nr > 1)
    {
        ++occ[nr];
    }
}


int main()
{
    eratosthenes();
    
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int n;
    cin >> n;

    vector<int> nrs(n);
    int init_gcd = 0;
    for (int &nr : nrs)
    {
        cin >> nr;

        init_gcd = gcd(init_gcd, nr);
    }
    for (const int &nr : nrs)
    {
        prime_fac(nr / init_gcd);
    }

    const int max_prime_occ = *max_element(begin(occ), end(occ));
    if (max_prime_occ == 0)
    {
        cout << "-1";
    }
    else
    {
        cout << n - max_prime_occ;
    }
}
