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
const int MAX_N = 1179858;
bitset<MAX_N + 1> is_prime = move(bitset<MAX_N + 1>().set());
vector<int> pref_pi(MAX_N + 1), pref_rub(MAX_N + 2);


void precalc_pi()
{
    is_prime[0] = is_prime[1] = pref_pi[2] = 1;
    for (int j = 4; j <= MAX_N; j += 2)
    {
        is_prime[j] = 0;
    }

    int i;
    for (i = 3; i * i <= MAX_N; i += 2)
    {
        if (is_prime[i])
        {
            for (int j = i * i; j <= MAX_N; j += i)
            {
                is_prime[j] = 0;
            }
        }
        pref_pi[i + 1] = pref_pi[i] = pref_pi[i - 1] + is_prime[i];
    }

    for (i += !(i % 2); i <= MAX_N; i += 2)
    {
        pref_pi[i + 1] = pref_pi[i] = pref_pi[i - 1] + is_prime[i];
    }
}


void precalc_rub()
{
    auto is_palindrome = [](int nr) -> bool
    {
        int aux = nr, rev = 0;
        while (nr)
        {
            rev = rev * 10 + nr % 10;
            nr /= 10;
        }
        return rev == aux;
    };

    // This variant is *way* too slow.
    /*
     *   auto is_palindrome2 = [](const string &nr) -> bool
     *   {
     *       for (int i = 0, len = nr.size(); 2  * i < len; ++i)
     *       {
     *           if (nr[i] != nr[len - 1 - i])
     *           {
     *               return false;
     *           }
     *       }
     *       return true;
     *   };
     */

    for (int nr = 1; nr <= MAX_N; ++nr)
    {
        pref_rub[nr] = pref_rub[nr - 1] + is_palindrome(nr);
    }
}


int main()
{
    precalc_pi();
    precalc_rub();
    
    ios::sync_with_stdio(0);
    cin.tie(0);

    int p, q;
    cin >> p >> q;

    int n;
    for (n = MAX_N; q * pref_pi[n] > p * pref_rub[n]; --n)
        ;
    cout << n;
}
