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
int cnt[1001];


void set_divs(int nr)
{
    for (int i = 1; i * i <= nr; ++i)
    {
        if (nr % i == 0)
        {
            ++cnt[i];
            if (i * i != nr)
            {
                ++cnt[nr / i];
            }
        }
    }
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int N;
    cin >> N;

    while (N--)
    {
        int nr;
        cin >> nr;

        set_divs(nr);
    }

    cout << max_element(begin(cnt) + 2, end(cnt)) - begin(cnt);
}
