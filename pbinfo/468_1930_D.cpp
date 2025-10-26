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
    ifstream cin("zen.in");
    ofstream cout("zen.out");

    int N, K;
    cin >> N >> K;

    deque<pair<ll, int>> last_K_nrs;

    auto get_min = [&last_K_nrs]() -> ll
    {
        return last_K_nrs.front().first;
    };

    auto add_elem = [&last_K_nrs](const ll elem_to_add, const int idx_elem) -> void
    {
        while (!last_K_nrs.empty() && elem_to_add <= last_K_nrs.back().first)
        {
            last_K_nrs.pop_back();
        }
        last_K_nrs.emplace_back(elem_to_add, idx_elem);
    };

    /**
     * @param idx: the index we are at, *while reading the input*, when removing/deleting the
     * front (front, since this is a modified *queue*, but nonetheless still a *queue*) element,
     * i.e. the K-th last element we inserted, since we need just the last K elements in our queue.
     * See the link at the bottom for another method to handle deleting an element using *this*
     * queue modification.
     */
    auto del_elem = [&last_K_nrs, &K](const int idx) -> void
    {
        if (!last_K_nrs.empty() && last_K_nrs.front().second == idx - K)
        {
            last_K_nrs.pop_front();
        }
    };
    
    ll cur_nr;
    add_elem(0, 0);
    for (int i = 1; i <= N; ++i)
    {
        cin >> cur_nr;

        cur_nr += get_min();
        del_elem(i);
        add_elem(cur_nr, i);
    }

    cout << cur_nr;
}


// Also see: https://cp-algorithms.com/data_structures/stack_queue_modification.html (it has been
// a huge help for this problem ;) ).
