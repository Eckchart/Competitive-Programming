#include <iostream>
#include <cmath>
#include <vector>
using namespace std;


inline bool can_be_changed(const short &nr)
{
    return nr % 2;
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    
    short n;
    int cur_val = 0;
    vector<short> nrs, divided_nrs;
    cin >> n;
    
    for (short i = 0; i < n; ++i)
    {
        short nr;
        cin >> nr;

        nrs.emplace_back(nr);
        divided_nrs.emplace_back(floor(nr / 2.0));
        cur_val += floor(nr / 2.0);
    }

    for (short i = 0; cur_val < 0; ++i)
    {
        if (can_be_changed(nrs[i]))
        {
            ++divided_nrs[i];
            ++cur_val;
        }
    }

    for (const short &nr : divided_nrs)
    {
        cout << nr << "\n";
    }
}