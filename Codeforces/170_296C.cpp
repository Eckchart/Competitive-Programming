#include <iostream>
#include <vector>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using pii = pair<int, int>;
using pll = pair<LL, LL>;


struct Op
{
    int l, r, d;
};


int main()
{
    cin.sync_with_stdio(0);

    int n, m, k;
    cin >> n >> m >> k;

    vector<LL> initial_arr, ops_diff_arr(n + 1), queries_diff_arr(m + 1);
    for (int i = 0; i < n; ++i)
    {
        int nr;
        cin >> nr;
        
        initial_arr.emplace_back(nr);
    }

    vector<Op> ops;
    for (int i = 0; i < m; ++i)
    {
        int l, r, d;
        cin >> l >> r >> d;

        ops.push_back({l - 1, r - 1, d});
    }

    for (int i = 0; i < k; ++i)
    {
        int x, y;
        cin >> x >> y;

        ++queries_diff_arr[x - 1];
        --queries_diff_arr[y];
    }
    
    for (int i = 0; i < m; ++i)
    {
        static int nr_times = 0;
        nr_times += queries_diff_arr[i];

        Op cur_op = ops[i];
        ops_diff_arr[cur_op.l] += (LL)cur_op.d * nr_times;
        ops_diff_arr[cur_op.r + 1] -= (LL)cur_op.d * nr_times;
    }

    for (int i = 0; i < n; ++i)
    {
        static LL cur_pref = 0;
        cout << (cur_pref += ops_diff_arr[i]) + initial_arr[i] << " ";
    }
}