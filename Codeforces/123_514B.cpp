#include <iostream>
#include <vector>
#include <set>
using namespace std;
using pd = pair<double, double>;
pd gun_coords;


inline long double get_slope(const pd &p1, const pd &p2 = gun_coords)
{
    return (p1.second - p2.second) / (p1.first - p2.first);
}


int main()
{
    cin.sync_with_stdio(0);

    int nr_storm_troopers;
    cin >> nr_storm_troopers >> gun_coords.first >> gun_coords.second;
    set<pd> distinct_lines;
    bool points_on_same_x_coord = false;

    for (int i = 0; i < nr_storm_troopers; ++i)
    {
        pd stormtrooper_coords;
        cin >> stormtrooper_coords.first >> stormtrooper_coords.second;

        if (stormtrooper_coords.first == gun_coords.first)
        {
            points_on_same_x_coord = true;
        }
        else
        {
            double free_term = (gun_coords.first * stormtrooper_coords.second - stormtrooper_coords.first * gun_coords.second)
                                / (gun_coords.first - stormtrooper_coords.first);
            distinct_lines.insert({get_slope(stormtrooper_coords), free_term});
        }
    }

    cout << distinct_lines.size() + points_on_same_x_coord;
}