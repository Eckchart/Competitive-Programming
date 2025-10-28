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
int cur_nr_ids = 1;


inline int get_id()
{
    return cur_nr_ids++;
}


void transitive_closure(const int nr_events, bitset<1001> (&is_reachable)[1001])
{
    for (int k = 1; k <= nr_events; ++k)
    {
        for (int i = 1; i <= nr_events; ++i)
        {
            for (int j = 1; j <= nr_events; ++j)
            {
                is_reachable[i][j] = is_reachable[i][j] | (is_reachable[i][k] & is_reachable[k][j]);
            }
        }
    }
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int NC;
    for (int CASE_NR = 1; cin >> NC, NC; ++CASE_NR, cur_nr_ids = 1)
    {
        unordered_map<string, int> id;
        id.reserve(4 * 500);
        id.max_load_factor(0.25);
        // Apparently the maximum number of total events is 200..
        bitset<1001> is_reachable[1001];
        int nr_events = 0;
        vector<string> all_events{""};
        for (int computation = 0; computation < NC; ++computation)
        {
            int NE;
            cin >> NE;

            vector<string> events(NE);
            for (string &event : events)
            {
                cin >> event;

                if (!id.count(event))
                {
                    id[event] = get_id();
                }
                all_events.emplace_back(event);
            }
            nr_events += NE;

            for (int event_nr1 = 0; event_nr1 < NE - 1; ++event_nr1)
            {
                const int id1 = id[events[event_nr1]], id2 = id[events[event_nr1 + 1]];
                is_reachable[id1][id2] = true;
            }
        }

        int NM;
        cin >> NM;

        while (NM--)
        {
            string event1, event2;
            cin >> event1 >> event2;

            const int id1 = id[event1], id2 = id[event2];
            is_reachable[id1][id2] = true;
        }

        transitive_closure(nr_events, is_reachable);

        vector<pair<string, string>> conc_events;
        for (int event1 = 1; event1 <= nr_events; ++event1)
        {
            for (int event2 = event1 + 1; event2 <= nr_events; ++event2)
            {
                if (!is_reachable[event1][event2] && !is_reachable[event2][event1])
                {
                    conc_events.push_back({all_events[event1], all_events[event2]});
                }
            }
        }

        if (conc_events.empty())
        {
            cout << "Case " << CASE_NR << ", no concurrent events.\n";
        }
        else
        {
            const int nr_conc_events = conc_events.size();
            cout << "Case " << CASE_NR << ", " << nr_conc_events << " concurrent events:\n";
            for (int i = 0; i < min(2, nr_conc_events); ++i)
            {
                const auto &conc_event = conc_events[i];
                
                cout << "(" + conc_event.first + "," + conc_event.second + ") ";
            }
            cout << "\n";
        }
    }
}
