#include <iostream>
#include <map>
#include <algorithm>
using namespace std;
using pii = pair<int, int>;
const int GRID_SIZE = 1e3;
pair<map<pii, long long>, map<pii, long long>> diags;


int main()
{
    cin.sync_with_stdio(0);

    int n;
    cin >> n;
    
    while (n--)
    {
        int x, y;
        cin >> x >> y;
        int main_diag = min(x - 1, y - 1), sec_diag = min(x - 1, GRID_SIZE - y);

        ++diags.first[{x - main_diag, y - main_diag}];
        ++diags.second[{x - sec_diag, y + sec_diag}];
    }

    long long res = 0;
    for (const auto &main_diag : diags.first)
    {
        res += (main_diag.second * (main_diag.second - 1)) / 2;
    }
    for (const auto &sec_diag : diags.second)
    {
        res += (sec_diag.second * (sec_diag.second - 1)) / 2;
    }

    cout << res;
}

