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
const int MAX_NR = 1e8 - 1;
vector<int> FP(MAX_NR + 1), occ(MAX_NR + 1);


int main()
{
    int n;
    scanf("%d", &n);

    while (n--)
    {
        int nr;
        scanf("%d", &nr);

        ++occ[nr];
    }

    iota(begin(FP), end(FP), 0);
    LL res = 0;
    for (int i = 2; i * i <= MAX_NR; ++i)
    {
        if (FP[i] == i)
        {
            res += (LL)occ[i] * i;

            for (int j = i * i; j <= MAX_NR; j += i)
            {
                if (FP[j] == j)
                {
                    res += (LL)occ[j] * i;
                    FP[j] = i;
                }
            }
        }
    }

    printf("%I64d", res);
}
