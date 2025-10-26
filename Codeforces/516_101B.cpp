#include "bits/stdc++.h"
#include <cassert>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pll = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;
const int M = 1e9 + 7;


int main()
{
    cin.tie(0)->sync_with_stdio(0);
// #define LOCAL
#ifdef LOCAL
    ifstream cin("input.txt");
    ofstream cout("output2.txt");
#endif
// #define LOCAL2
#ifdef LOCAL2
    const auto Start = chrono::high_resolution_clock::now();
#endif


    int n, m;
    cin >> n >> m;

    struct Event
    {
        int upto, sign, stop;
        inline bool operator<(const Event &other)
        {
            return this->upto < other.upto;
        }
    };
    vector<Event> events;
    vector<int> coords;
    for (int i = 0; i < m; ++i)
    {
        int s, t;
        cin >> s >> t;

        coords.emplace_back(s);
        coords.emplace_back(t);
        coords.emplace_back(t - 1);
        events.push_back({t - 1, 1, t});
        if (s - 1 >= 0)
        {
            events.push_back({s - 1, -1, t});
            coords.emplace_back(s - 1);
        }
    }
    sort(begin(events), end(events));
    sort(begin(coords), end(coords));
    coords.erase(unique(begin(coords), end(coords)), end(coords));

    unordered_map<int, int> cnt, pref_cnt;
    cnt.reserve(4 * 8 * m), cnt.max_load_factor(0.25);
    pref_cnt.reserve(4 * 8 * m), pref_cnt.max_load_factor(0.25);
    cnt[0] = 1;
    for (const auto &event : events)
    {
        // It doesn't work if we don't update 'pref_cnt' using the actual coordinates,
        // and instead do it with 'last_stop' and 'event.upto' (like I was doing it
        // the very first times); counter-test:
        /* 3 2
         * 0 1
         * 1 3
         */
        for (static int i{}; coords[i] <= event.upto; ++i)
        {
            int cur_val = cnt[coords[i]] + pref_cnt[coords[max(0, i - 1)]];
            if (cur_val >= M)
            {
                cur_val -= M;
            }
                /* assert(!pref_cnt.count(coords[i])); */
            pref_cnt[coords[i]] = cur_val;
        }
        int cur_val = cnt[event.stop];
            /* assert(pref_cnt.count(event.upto)); */
        cur_val += event.sign * pref_cnt[event.upto];
        if (cur_val >= M)
        {
            cur_val -= M;
        }
        if (cur_val < 0)
        {
            cur_val += M;
        }
        cnt[event.stop] = cur_val;
    }

    cout << cnt[n];
    

#ifdef LOCAL2
    const auto End = chrono::high_resolution_clock::now();
    cerr << "TIME TAKEN: " << setprecision(9) << fixed << chrono::duration<ld>(End - Start).count() << "s.\n";
#endif 
}
