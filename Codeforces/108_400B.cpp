#include <iostream>
#include <set>
using namespace std;
short pos_dwarf[1000], pos_candy[1000];
set<short> pos_diffs;


int main()
{
    cin.sync_with_stdio(0);

    short n, m;
    cin >> n >> m;

    for (short i = 0; i < n; ++i)
    {
        for (short j = 0; j < m; ++j)
        {
            char chr;
            cin >> chr;

            if (chr == 'G')
            {
                pos_dwarf[i] = j;
            }
            else if (chr == 'S')
            {
                pos_candy[i] = j;
            }
        }
        if (pos_candy[i] < pos_dwarf[i])
        {
            cout << "-1";
            return 0;
        }
        pos_diffs.emplace(pos_dwarf[i] - pos_candy[i]);
    }

    cout << pos_diffs.size();
}