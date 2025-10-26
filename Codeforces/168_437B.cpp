#include <iostream>
#include <vector>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using pii = pair<int, int>;
using pll = pair<LL, LL>;


int get_lowbit(const int &nr)
{
    return nr & -nr;
}


int main()
{
    cin.sync_with_stdio(0);

    int sum, limit;
    cin >> sum >> limit;
    
    vector<int> res_set;
    for (int nr = limit; nr && sum; --nr)
    {
        if (get_lowbit(nr) <= sum)
        {
            sum -= get_lowbit(nr);
            res_set.emplace_back(nr);
        }
    }

    if (sum > 0)
    {
        cout << "-1";
        return 0;
    }

    cout << res_set.size() << "\n";
    for (const int &nr : res_set)
    {
        cout << nr << " ";
    }
}
