#include "bits/stdc++.h"
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pll = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;
// #define LOCAL
#ifdef LOCAL
ifstream cin("input.txt");
ofstream cout("output2.txt");
#else
ifstream cin("aranjare3.in");
ofstream cout("aranjare3.out");
#endif
#define cin ::cin
#define cout ::cout


int main()
{
    int N;
    cin >> N;
    stack<int> stks[3];
    for (int i = 0; i < N; ++i)
    {
        int nr;
        cin >> nr;
        stks[0].emplace(nr);
    }
    vector<pi> ops;
    
    auto do_op = [&](const int from_stk, const int to_stk) -> void
    {
        assert(!stks[from_stk].empty());
        stks[to_stk].emplace(stks[from_stk].top());
        stks[from_stk].pop();
        ops.emplace_back(from_stk, to_stk);
    };
    
    // Sorts the first 'nr_elems_to_sort' elements of the stack 'main_stk' using 2 auxiliary stacks 'aux_stk1', 'aux_stk2', in ('incr_order' ? increasing : decreasing) order.
    auto merge_sort = [&](auto &self, const int main_stk, const int nr_elems_to_sort, const int aux_stk1, const int aux_stk2, const bool incr_order) -> void
    {
        if (nr_elems_to_sort <= 1)
        {
            return;
        }
        int size1{nr_elems_to_sort / 2}, size2{nr_elems_to_sort - nr_elems_to_sort / 2};
        for (int i = 0; i < size1; ++i)
        {
            do_op(main_stk, aux_stk1);
        }
        for (int i = 0; i < size2; ++i)
        {
            do_op(main_stk, aux_stk2);
        }
        self(self, aux_stk1, nr_elems_to_sort / 2, main_stk, aux_stk2, !incr_order);
        self(self, aux_stk2, nr_elems_to_sort - nr_elems_to_sort / 2, main_stk, aux_stk1, !incr_order);
        while (size1 && size2)
        {
            if (incr_order ? stks[aux_stk1].top() < stks[aux_stk2].top() : stks[aux_stk1].top() > stks[aux_stk2].top())
            {
                do_op(aux_stk1, main_stk);
                --size1;
            }
            else
            {
                do_op(aux_stk2, main_stk);
                --size2;
            }
        }
        for ( ; size1--; do_op(aux_stk1, main_stk))
            ;
        for ( ; size2--; do_op(aux_stk2, main_stk))
            ;
    };

    merge_sort(merge_sort, 0, N, 1, 2, true);
    cout << "2 " << ops.size() << "\n";
    for (const auto &op : ops)
    {
        cout << op.first << " " << op.second << "\n";
    }
}
