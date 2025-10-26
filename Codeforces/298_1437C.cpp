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


pii get_min_dist(const int nr, const bitset<100000> &was_used)
{
    for (int cand_nr1 = nr, cand_nr2 = nr; ; --cand_nr1, ++cand_nr2)
    {
        if (cand_nr1 > 0 && !was_used[cand_nr1])
        {
            return {nr - cand_nr1, cand_nr1};
        }
        else if (!was_used[cand_nr2])
        {
            return {cand_nr2 - nr, cand_nr2};
        }
    }
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int t;
    cin >> t;

    while (t--)
    {
        int n;
        cin >> n;

        vector<int> nrs(n);
        for (int &nr : nrs)
        {
            cin >> nr;
        }
        sort(begin(nrs), end(nrs));

        vector<bool> is_del(n);
        bitset<100000> was_used;
        bitset<201> del_this_it;
        int nr_del = 0, res = 0;
        for (int dist = 0; nr_del != n; ++dist)
        {
            for (int i = 0; i < n; ++i)
            {
                if (is_del[i] || del_this_it[nrs[i]])
                {
                    continue;
                }

                auto p = get_min_dist(nrs[i], was_used);
                cerr << "p: {" << p.first << ", " << p.second << "}" << endl;
                if (p.first == dist)
                {
                    res += p.first;
                    was_used[p.second] = 1;
                    is_del[i] = true;
                    ++nr_del;
                    del_this_it[nrs[i]] = 1;
                }
            }
            del_this_it.reset();
        }

        cout << res << "\n";
    }
}
