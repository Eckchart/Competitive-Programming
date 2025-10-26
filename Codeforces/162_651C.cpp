#include <iostream>
#include <vector>
#include <map>
using namespace std;
using ULL = unsigned long long;
using LL = long long;
using pii = pair<int, int>;


int main()
{
    cin.sync_with_stdio(0);

    int n;
    cin >> n;

    vector<pii> all_watchmen;
    map<pii, int> same_pos_watchmen;
    while (n--)
    {
        pii watchman;
        cin >> watchman.first >> watchman.second;

        ++same_pos_watchmen[watchman];
        all_watchmen.emplace_back(watchman);
    }

    map<pii, int> cnt_coords;
    for (const pii &watchman : all_watchmen)
    {
        ++cnt_coords[{watchman.first, 1e9 + 1}];
        ++cnt_coords[{1e9 + 1, watchman.second}];
    }

    LL res = 0;
    for (const auto &cnt_coord : cnt_coords)
    {
        res += ((LL)cnt_coord.second * (cnt_coord.second - 1)) / 2;
    }
    for (const auto &same_pos_cnt : same_pos_watchmen)
    {
        res -= ((LL)same_pos_cnt.second * (same_pos_cnt.second - 1)) / 2;
    }

    cout << res;
}
