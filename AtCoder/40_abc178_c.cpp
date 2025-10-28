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
const int M = 1e9 + 7;


inline LL my_mod(const LL a)
{
    return (a % M + M) % M;
}


LL mod_exp(LL a, LL b)
{
    LL res = 1;
    while (b)
    {
        if (b % 2)
        {
            res = my_mod(res * a);
        }
        a = my_mod(a * a);
        b /= 2;
    }
    return res;
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int N;
    cin >> N;

    cout << my_mod(mod_exp(10, N) - 2 * mod_exp(9, N) + mod_exp(8, N));
}
