#include <fstream>
#include <iostream>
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
#include <tuple>
#include <forward_list>
#include <array>
#include <cstring>
#include <cmath>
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
const int MAX_NR = 4e5, SQRT_MAX_NR = 632;  // = sqrt(MAX_NR)
bitset<MAX_NR + 1> was_added, was_processed;
bitset<SQRT_MAX_NR + 1> is_prime = move(bitset<SQRT_MAX_NR + 1>().set());
vector<int> primes{2};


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


int get_nr_divs(int nr)
{
    int nr_divs = 1;
    for (const int &prime : primes)
    {
        if (prime * prime > nr)
        {
            break;
        }
        int cur_pow = 0;
        while (nr % prime == 0)
        {
            nr /= prime;
            ++cur_pow;
        }
        nr_divs *= cur_pow + 1;
    }
    if (nr > 1)
    {
        nr_divs *= 2;
    }

    return nr_divs;
}


int main()
{
    eratosthenes();
    
    ifstream cin("masterpiece001.in");
    ofstream cout("masterpiece001.out");

    int n;
    cin >> n;

    int max_divs = 0;
    while (n--)
    {
        int nr;
        cin >> nr;

        if (was_processed[nr])
        {
            continue;
        }
        was_processed[nr] = true;

        int nr_divs = get_nr_divs(nr);
        if (nr_divs > max_divs)
        {
            max_divs = nr_divs;
            was_added.reset();
            was_added[nr] = true;
        }
        else if (nr_divs == max_divs)
        {
            was_added[nr] = true;
        }
    }

    for (int cur_nr = 1; cur_nr <= MAX_NR; ++cur_nr)
    {
        if (was_added[cur_nr])
        {
            cout << cur_nr << " ";
        }
    }
}
