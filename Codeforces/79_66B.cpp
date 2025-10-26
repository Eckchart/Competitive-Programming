#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    short n;
    vector<int> nrs;
    cin >> n;

    for (short i = 0, nr; i < n; ++i)
    {
        cin >> nr;
        nrs.emplace_back(nr);
    }

    // Put cloud on i.
    short max_watered_sections = 0;
    for (short i = 0, cur_watered_sections = 1; i < n; ++i, cur_watered_sections = 1)
    {
        // Get right count.
        for (short j = i + 1; j < n; ++j)
        {
            if (nrs[j] > nrs[j - 1])
            {
                break;
            }
            else
            {
                ++cur_watered_sections;
            }
        }
        // Get left count.
        for (short j = i - 1; ~j; --j)
        {
            if (nrs[j] > nrs[j + 1])
            {
                break;
            }
            else
            {
                ++cur_watered_sections;
            }
        }

        max_watered_sections = max(max_watered_sections, cur_watered_sections);
    }

    cout << max_watered_sections;
}


// Pretty similar to pbinfo Turnuri, but not that much, if you actually
// understand it.
