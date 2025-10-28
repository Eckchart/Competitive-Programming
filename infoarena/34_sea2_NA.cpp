#include <fstream>
#include <iostream>
#include <cstdio>
#include <string>
#include <stack>
#include <queue>
#include <deque>
#include <cassert>
#include <random>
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
#include <tuple>
#include <forward_list>
#include <array>
#include <cstring>
#include <cmath>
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
    ifstream cin("sea2.in");
    ofstream cout("sea2.out");

    int N;
    cin >> N;

    set<pii> ships;
    int cur_nr_ships_not_destroyed = 0;
    while (N--)
    {
        pii cur_ship;
        cin >> cur_ship.first >> cur_ship.second;

        const auto first_bigger = ships.upper_bound(cur_ship);
        if (first_bigger != end(ships) && first_bigger->second > cur_ship.second)
        {
            cout << "-1\n";
        }
        else
        {
            ships.emplace(cur_ship);
            ++cur_nr_ships_not_destroyed;
            auto del_cand = ships.find(cur_ship);
            // This condition is because '--begin(ships)' is U.B., and
            // infoarena actually gives R.T.E. for that (or at least I
            // think that's what happens).
            if (del_cand == begin(ships))
            {
                cout << cur_nr_ships_not_destroyed << "\n";
                continue;
            }

            for (--del_cand; del_cand != begin(ships) && cur_ship.second > del_cand->second; )
            {
                auto aux_it = del_cand;
                --aux_it;
                ships.erase(del_cand);
                --cur_nr_ships_not_destroyed;
                del_cand = aux_it;
            }
            if (cur_ship.second > begin(ships)->second)
            {
                --cur_nr_ships_not_destroyed;
                ships.erase(begin(ships));
            }

            cout << cur_nr_ships_not_destroyed << "\n";
        }
    }
}
