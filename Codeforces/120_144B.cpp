#include <iostream>
#include <algorithm>
#include <vector>
#include <set>
using namespace std;


inline int sq(const int &a)
{
    return a * a;
}


int main()
{
    cin.sync_with_stdio(0);

    int xa, ya, xb, yb, n;
    cin >> xa >> ya >> xb >> yb;
    cin >> n;
    vector<pair<int, int>> gens_coords;
    set<pair<int, int>> warm_generals;

    for (int y = min(ya, yb); y <= max(ya, yb); ++y)
    {
        gens_coords.push_back({min(xa, xb), y});
        gens_coords.push_back({max(xa, xb), y});
    }
    for (int x = min(xa, xb) + 1; x < max(xa, xb); ++x)
    {
        gens_coords.push_back({x, min(ya, yb)});
        gens_coords.push_back({x, max(ya, yb)});
    }

    while (n--)
    {
        int x, y, r;
        cin >> x >> y >> r;
        for (const auto &gen_coord : gens_coords)
        {
            if (sq(x - gen_coord.first) + sq(y - gen_coord.second) <= sq(r))
            {
                warm_generals.emplace(gen_coord);
            }
        }
    }

    cout << gens_coords.size() - warm_generals.size();
}