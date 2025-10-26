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

    int n;
    cin >> n;

    vector<pair<int, string>> ppl(n);
    for (auto &person : ppl)
    {
        cin >> person.second >> person.first;
    }
    sort(begin(ppl), end(ppl), greater<pair<int, string>>());

    vector<pair<int, string>> res(n);
    for (int i = 0; i < n; ++i)
    {
        const auto &cur_person = ppl[i];

        int avail_pos;
        for (avail_pos = cur_person.first; avail_pos < n && res[avail_pos].first; ++avail_pos)
            ;
        if (avail_pos == n)  // No available correct position.
        {
            cout << "-1";
            return 0;
        }
        res[avail_pos] = {i + 1, cur_person.second};
    }

    for (const auto &person : res)
    {
        cout << person.second + " " << person.first << "\n";
    }
}
