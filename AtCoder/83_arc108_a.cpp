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


void solve(const ll S, const ll P)
{
    for (ll i = 1; i * i <= P; ++i)
    {
        if (P % i == 0 && i + P / i == S)
        {
            cout << "Yes";
            exit(0);
        }
    }
    cout << "No";
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    ll S, P;
    cin >> S >> P;

    solve(S, P);
}
