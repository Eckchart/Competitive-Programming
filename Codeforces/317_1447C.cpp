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


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int t;
    cin >> t;

    while (t--)
    {
        int n;
        ll W;
        cin >> n >> W;

        vector<pii> weights(n);
        int bet_idx = -1;
        for (int i = 0; i < n; ++i)
        {
            cin >> weights[i].first;
            weights[i].second = i + 1;

            if ((W + 1) / 2 <= weights[i].first && weights[i].first <= W)
            {
                bet_idx = i + 1;
            }
        }
        if (~bet_idx)
        {
            cout << "1\n" << bet_idx << "\n";
            continue;
        }

        ll min_req = (W + 1) / 2;
        vector<int> res_idxs;
        for (int i = 0; i < n && min_req > 0; ++i)
        {
            if (weights[i].first > W)
            {
                continue;
            }
            
            min_req -= weights[i].first;
            res_idxs.emplace_back(weights[i].second);
        }

        if (min_req <= 0)
        {
            cout << res_idxs.size() << "\n";
            for (const int idx : res_idxs)
            {
                cout << idx << " ";
            }
            cout << "\n";
        }
        else
        {
            cout << "-1\n";
        }
    }
}
