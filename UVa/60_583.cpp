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
const int SQRT_MAX_NR = 46340;  // = sqrt(2^31)
bitset<SQRT_MAX_NR + 1> is_prime = move(bitset<SQRT_MAX_NR + 1>().set());
vector<LL> primes = {2};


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


void print_prime_facs(LL nr)
{
    for (const int &prime : primes)
    {
        if (prime * prime > nr)
        {
            break;
        }
        
        while (nr % prime == 0)
        {
            nr /= prime;
            cout << prime;
            if (nr != 1)
            {
                cout << " x ";
            }
        }
    }

    if (nr != 1)
    {
        cout << nr;
    }
    cout << "\n";
}


int main()
{
    eratosthenes();
    
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    LL g;
    while (cin >> g && g)
    {
        cout << g << " = ";
        if (g < 0)
        {
            cout << "-1 x ";
        }

        print_prime_facs(abs(g));
    }
}
