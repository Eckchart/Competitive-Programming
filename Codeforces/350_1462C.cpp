#include <bits/stdc++.h>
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
    ios::sync_with_stdio(0);
    cin.tie(0);

    int t;
    cin >> t;

    while (t--)
    {
        static const int max_vals[] = {0, 9, 17, 24, 30, 35, 39, 42, 44, 45};
        
        int x;
        cin >> x;

        if (x > 45)
        {
            cout << "-1\n";
            continue;
        }

        int nr_digs_ans;
        for (nr_digs_ans = 1; max_vals[nr_digs_ans] < x; ++nr_digs_ans)
            ;
        vector<int> res(nr_digs_ans);
        iota(begin(res), end(res), 10 - nr_digs_ans);
        int cur_val = max_vals[nr_digs_ans];
        while (cur_val-- != x)
        {
            --res.front();
        }

        for (const int dig : res)
        {
            cout << dig;
        }
        cout << "\n";
    }
}
