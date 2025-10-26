#include <bits/stdc++.h>
#include <cassert>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pl = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;


int main()
{
    ifstream cin("ambuscada.in");
    ofstream cout("ambuscada.out");

    int N, M, V;
    cin >> N >> M >> V;

    // Quite obvious we need a multiset and *NOT* just a set, because of duplicate events (e.g. 3 4 3 and 2 4 3
    // will both produce the event {5, -3}, which must be taken into account both times, unless you do some
    // shenanigans when reading the events, in order to avoid having duplicate events in the container, but
    // imo this is simply not worth it). You could also use a (multi)map, (std::)vector (+ std::sort, to actually sort
    // the events, which is obviously crucial in order for this to work), etc.
    multiset<pi> events;
    while (M--)
    {
        int i, j, k;
        cin >> i >> j >> k;

        events.emplace(i, k);
        events.emplace(j + 1, -k);
    }

    int last_idx{}, nr_dead{};
    ll cur_seg_damage{};
    for (const auto &event : events)
    {
        if (cur_seg_damage >= V)
        {
            nr_dead += event.first - last_idx;
        }
        cur_seg_damage += event.second;
        last_idx = event.first;
    }

    cout << N - nr_dead;
}

