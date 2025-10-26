#include <iostream>
#include <iomanip>
#include <algorithm>
#include <vector>
using namespace std;


inline bool sort_comp(const pair<short, double> &dwarf1, const pair<short, double> &dwarf2)
{
    if (dwarf1.second != dwarf2.second)    
    {
        return dwarf1.second > dwarf2.second;
    }
    return dwarf1.first < dwarf2.first;
}


int main()
{
    cin.sync_with_stdio(0);

    int n, t1, t2, k;
    cin >> n >> t1 >> t2 >> k;

    vector<pair<short, double>> res_table;
    for (short i = 0; i < n; ++i)
    {
        int a, b;
        cin >> a >> b;

        res_table.push_back({i, max(t1 * a * (100 - k) / 100.0 + t2 * b, t1 * b * (100 - k) / 100.0 + t2 * a)});
    }

    sort(begin(res_table), end(res_table), sort_comp);

    for (const auto &dwarf : res_table)
    {
        cout << dwarf.first + 1 << " " << setprecision(2) << fixed << dwarf.second << "\n";
    }
}