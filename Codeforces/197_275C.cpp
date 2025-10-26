#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
const int MAX_NR = 1e9;
// 'bitset' doesn't work because of some GCC bug, supposedly;
// see https://stackoverflow.com/questions/41586330 or
// https://stackoverflow.com/questions/21461426.
// bitset<MAX_NR + 1> was_elim;
// 'vector<bool>' works fine.
vector<bool> was_elim(MAX_NR + 1);


int main()
{
    cin.sync_with_stdio(0);

    int n, k;
    cin >> n >> k;

    vector<int> nrs(n);
    for (int &nr : nrs)
    {
        cin >> nr;
    }
    sort(begin(nrs), end(nrs));

    int max_set_size = 0;
    for (const int &nr : nrs)
    {
        if (!was_elim[nr])
        {
            if (k <= MAX_NR / nr)
            {
                was_elim[nr * k] = true;
            }
            ++max_set_size;
        }
    }

    cout << max_set_size;
}
