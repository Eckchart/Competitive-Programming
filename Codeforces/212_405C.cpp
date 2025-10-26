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


int main()
{
    int n;
    scanf("%d", &n);

    bool cur_usq = 0;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= n; ++j)
        {
            bool nr;
            scanf("%d", &nr);

            if (i == j)
            {
                cur_usq ^= nr;
            }
        }
    }

    int q;
    scanf("%d", &q);

    while (q--)
    {
        int query_type;
        scanf("%d", &query_type);

        switch (query_type)
        {
        case 1:
            static int _;
            scanf("%d", &_);

            cur_usq ^= 1;
            
            break;
        case 2:
            scanf("%d", &_);

            cur_usq ^= 1;
            
            break;

        default:
            printf("%d", cur_usq);
        }
    }
}
