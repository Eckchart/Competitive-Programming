#include <iostream>
#include <vector>
using namespace std;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n;
    cin >> n;
    vector<int> nrs(1);

    for (int i = 0; i < n; ++i)
    {
        int nr;
        cin >> nr;

        nrs.emplace_back(nr);
    }

    int res = 0, cur_val = 0;
    for (int i = 0; i < n; ++i)
    {
        cur_val += nrs[i] - nrs[i + 1];
        if (cur_val < 0)
        {
            res += -cur_val;
            cur_val = 0;
        }
    }

    cout << res;
}
