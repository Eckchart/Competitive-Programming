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

    int N, M, nr[4]{-1, -1, -1, -1};
    cin >> N >> M;

    while (M--)
    {
        int s, c;
        cin >> s >> c;

        if (s == 1 && c == 0 && N != 1)
        {
            cout << "-1";
            return 0;
        }
        if (nr[s] != -1 && nr[s] != c)
        {
            cout << "-1";
            return 0;
        }

        nr[s] = c;
    }

    if (nr[1] == -1)
    {
        if (N == 1)
        {
            nr[1] = 0;
        }
        else
        {
            nr[1] = 1;
        }
    }
    for (int i = 1; i <= N; ++i)
    {
        if (nr[i] == -1)
        {
            ++nr[i];
        }
        cout << nr[i];
    }
}
