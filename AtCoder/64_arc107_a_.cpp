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
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using pdd = pair<double, double>;
using pld = pair<ld, ld>;
const int M = 998244353, mod_inverse_8 = 873463809;


inline ll my_mod(const ll a)
{
    return (a % M + M) % M;
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    ll A, B, C;
    cin >> A >> B >> C;

    const ll v1 = my_mod(my_mod(A * B) * C);
    const ll v2 = my_mod(my_mod((A + 1) * (B + 1)) * (C + 1));
    cout << my_mod(my_mod(v1 * v2) * mod_inverse_8);
}
