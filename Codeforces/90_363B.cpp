#include <iostream>
#include <vector>
using namespace std;


int main()
{
    cin.sync_with_stdio(0);

    int n, k;
    cin >> n >> k;
    vector<int> pref_sums = {0};
    
    for (int i = 0; i < n; ++i)
    {
        short nr;
        cin >> nr;

        pref_sums.emplace_back(nr + pref_sums.back());
    }

    int min_sum = 1e8, min_removed_planks = 0;
    for (int i = 1; i + k - 1 <= n; ++i)
    {
        if (pref_sums[i + k - 1] - pref_sums[i - 1] < min_sum)
        {
            min_sum = pref_sums[i + k - 1] - pref_sums[i - 1];
            min_removed_planks = i;
        }
    }

    cout << min_removed_planks;
}