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


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.precision(9);
    cout.flags(ios::fixed);

    int N;
    cin >> N;

    LL manhattan = 0, chebyshev = 0;
    double euclidean = 0;
    while (N--)
    {
        LL x;
        cin >> x;

        manhattan += abs(x);
        euclidean += abs(x * x);
        chebyshev = max(chebyshev, abs(x));
    }

    cout << manhattan << "\n" << sqrt(euclidean) << "\n" << chebyshev;
}
