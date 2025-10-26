#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;
using LL = long long;


inline LL get_pref_sum(const int &left, const int &right, const vector<LL> &pref_sums_vec)
{
    return pref_sums_vec[right] - pref_sums_vec[left - 1];
}


int main()
{
    cin.sync_with_stdio(0);

    int n;
    cin >> n;
    vector<int> sorted_nrs = {0};
    vector<LL> pref_sums_nrs = {0}, pref_sum_sorted_nrs(n + 1);

    for (int i = 0; i < n; ++i)
    {
        int nr;
        cin >> nr;

        sorted_nrs.emplace_back(nr);
        pref_sums_nrs.emplace_back(nr + pref_sums_nrs.back());
    }

    sort(begin(sorted_nrs) + 1, end(sorted_nrs));
    // Note: if the initial given array's elements don't have the same type as the prefix sums
    // array, in this case, the prefix sums overflow! Not changing the 'sorted_nrs' array's elements
    // to 'LL' type since it isn't needed here, instead I'll do it more manually and let implicit type
    // casting do its thing (or whatever it's called).
    // partial_sum(begin(sorted_nrs) + 1, end(sorted_nrs), begin(pref_sum_sorted_nrs) + 1);
    for (int i = 1; i <= n; ++i)
    {
        pref_sum_sorted_nrs[i] = pref_sum_sorted_nrs[i - 1] + sorted_nrs[i];
    }

    int m;
    cin >> m;

    while (m--)
    {
        short command;
        int left, right;
        cin >> command >> left >> right;

        switch (command)
        {
        case 1:
            cout << get_pref_sum(left, right, pref_sums_nrs) << "\n";
            
            break;

        default:
            cout << get_pref_sum(left, right, pref_sum_sorted_nrs) << "\n";
        }
    }
}
