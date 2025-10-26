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
const int MAX_LEN = 1e3;
bitset<MAX_LEN + 1> is_prime = move(bitset<MAX_LEN + 1>().set());


void eratosthenes()
{
    is_prime[0] = is_prime[1] = 0;

    for (int j = 4; j <= MAX_LEN; j += 2)
    {
        is_prime[j] = 0;
    }

    for (int i = 3; i * i <= MAX_LEN; i += 2)
    {
        if (is_prime[i])
        {
            for (int j = i * i; j <= MAX_LEN; j += i)
            {
                is_prime[j] = 0;
            }
        }
    }
}


int main()
{
    eratosthenes();
    
    ios::sync_with_stdio(0);
    cin.tie(0);

    string s;
    cin >> s;
    s = '?' + s;

    int len = s.size() - 1, occ['z' + 1]{};
    vector<int> primes;
    for (int nr = 1; nr <= len; ++nr)
    {
        // If we check if a number is prime in O(sqrt(n)), then for maximum len = 10^3,
        // we'll have made 'len * (sqrt(1) + sqrt(2) +...+ sqrt(len))' ~= 21.097.000 operations,
        // which, I suppose, is too much for 1s TL in this case, but you should perhaps still
        // research / ask about this a bit more..
        if (2 * nr <= len && is_prime[nr])
        {
            primes.emplace_back(nr);
        }
        ++occ[s[nr]];
    }
    sort(begin(s) + 1, end(s), [&](const char chr1, const char chr2)
    {
        return occ[chr1] > occ[chr2];
    });

    bitset<MAX_LEN + 1> req_eq;
    for (const int &prime : primes)
    {
        for (int j = prime; j <= len; j += prime)
        {
            req_eq.set(j);
        }
    }

    int min_same = req_eq.count();
    if (occ[s[1]] < min_same)
    {
        cout << "NO";
    }
    else
    {
        cout << "YES\n";
        int rep_idx = 1, non_rep_idx = len;
        for (int i = 1; i <= len; ++i)
        {
            if (req_eq[i])
            {
                cout << s[rep_idx++];
            }
            else
            {
                cout << s[non_rep_idx--];
            }
        }
    }
}
