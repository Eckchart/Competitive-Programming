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


int mod_exp(int exp, const int m = M - 1, LL base = 3)
{
    LL res = 1;
    while (exp)
    {
        if (exp % 2)
        {
            res = (res * base) % m;
        }
        base = (base * base) % m;
        exp /= 2;
    }
    return res;
}


int towerColoring(int n)
{
    return mod_exp(mod_exp(n), M);
}
