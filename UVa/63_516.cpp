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
const int MAX_NR = 32767;
bitset<MAX_NR + 1> is_prime = move(bitset<MAX_NR + 1>().set());
vector<int> primes = {2};
vector<vector<int>> res(MAX_NR + 1);


int pow(int a, int b)
{
    int res = 1;
    for (; b--; res *= a)
        ;
    return res;
}


void eratosthenes()
{
    is_prime[0] = is_prime[1] = false;
    for (int j = 4; j <= MAX_NR; j += 2)
    {
        is_prime[j] = false;
    }
    
    int i;
    for (i = 3; i * i <= MAX_NR; i += 2)
    {
        if (is_prime[i])
        {
            primes.emplace_back(i);
            for (int j = i * i; j <= MAX_NR; j += i)
            {
                is_prime[j] = false;
            }
        }
    }

    for (i += !(i % 2); i <= MAX_NR; i += 2)
    {
        if (is_prime[i])
        {
            primes.emplace_back(i);
        }
    }
}


void precalc_prime_fac()
{
    for (int it_nr = 2; it_nr <= MAX_NR; ++it_nr)
    {
        int nr = it_nr;
        for (const int &prime : primes)
        {
            if (prime * prime > nr)
            {
                break;
            }

            static int cur_pow = 0;
            while (nr % prime == 0)
            {
                nr /= prime;
                ++cur_pow;
            }
            if (cur_pow)
            {
                res[it_nr].insert(end(res[it_nr]), {cur_pow, prime});
            }
            cur_pow = 0;
        }

        if (nr > 1)
        {
            res[it_nr].insert(end(res[it_nr]), {1, nr});
        }
    }
}


int main()
{
    eratosthenes();
    precalc_prime_fac();
    
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    string line;
    while (getline(cin, line) && line.front() != '0')
    {
        istringstream line_str(line);
        string prime, exp;

        int res_nr = 1;
        while (line_str >> prime >> exp)
        {
            res_nr *= pow(stoi(prime), stoi(exp));
        }

        --res_nr;
        for (int i = res[res_nr].size() - 1; i > 0; --i)
        {
            cout << res[res_nr][i] << " ";
        }
        cout << res[res_nr].front() << "\n";
    }
}
