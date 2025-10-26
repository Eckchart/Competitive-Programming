#include <iostream>
#include <set>
#include <vector>
using namespace std;
const int MAX_SIZE = 1e5;


int main()
{
    cin.sync_with_stdio(0);

    int n;
    cin >> n;
    vector<pair<int, int>> last_pos(MAX_SIZE + 1, {-1, 0});
    set<int> nrs;

    for (int i = 0; i < n; ++i)
    {
        int nr;
        cin >> nr;

        nrs.emplace(nr);
        if (last_pos[nr].first == -1)
        {
            last_pos[nr].first = i;
        }
        else if (last_pos[nr].first != -2)
        {
            if (last_pos[nr].second == 0)
            {
                last_pos[nr].second = i - last_pos[nr].first;
            }
            // ALL same numbers' positions must be in an arithmetic progression, i.e.,
            // you can't have the positions of some same numbers not be in an arithmetic
            // progression, but some other positions of the same numbers be in an arithmetic
            // progression and output that or anything.
            else if (i - last_pos[nr].first != last_pos[nr].second)
            {
                last_pos[nr].first = -2;
                continue;
            }
            last_pos[nr].first = i;
        }
    }

    vector<pair<int, int>> res;
    for (const int &nr : nrs)
    {
        // Yes, 'last_pos[nr].first' won't ever be -1 here.
        if (last_pos[nr].first != -2)
        {
            res.push_back({nr, last_pos[nr].second});
        }
    }

    cout << res.size() << "\n";
    for (const auto &prog : res)
    {
        cout << prog.first << " " << prog.second << "\n";
    }
}