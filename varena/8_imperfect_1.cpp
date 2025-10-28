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
/*using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using pdd = pair<double, double>;
using pld = pair<ld, ld>;*/
// Apparently it doesn't compile with these on varena, bleh!


inline int my_mod(const int a, const int m)
{
    return (a % m + m) % m;
}


int main()
{
    ifstream cin("imperfect.in");
    ofstream cout("imperfect.out");

    int N, K;
    cin >> N >> K;

    vector<int> nrs(N), occ(K);
    for (int &nr : nrs)
    {
        cin >> nr;

        ++occ[my_mod(nr, K)];
    }

    int res = 0;
    for (const int nr : nrs)
    {
        if (occ[my_mod(K - my_mod(nr, K), K)] >= 1 + (my_mod(2 * nr, K) == 0))
        {
            continue;
        }

        ++res;
    }

    cout << res;
}
