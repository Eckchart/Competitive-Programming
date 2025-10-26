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
const int M = 1e9 + 7;


inline LL my_mod(const LL a)
{
    return (a % M + M) % M;
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    LL a, b;
    cin >> a >> b;

    LL res = my_mod((b * (b - 1)) / 2);
    res = my_mod(res * my_mod(b * my_mod((a * (a + 1)) / 2) + a));
    
    cout << res;
}
