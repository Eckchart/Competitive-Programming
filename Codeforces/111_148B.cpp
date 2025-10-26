#include <iostream>
#include <algorithm>
using namespace std;


int main()
{
    cin.sync_with_stdio(0);

    double princess_speed, dragon_speed, t, f, castle_pos;
    cin >> princess_speed >> dragon_speed >> t >> f >> castle_pos;

    if (dragon_speed < princess_speed)
    {
        cout << 0;
        return 0;
    }

    double nr_bijoux = 0, princess_pos = t * princess_speed;

    while (princess_pos < castle_pos)
    {
        double r = princess_pos / (dragon_speed - princess_speed);
        princess_pos += r * princess_speed;

        if (princess_pos >= castle_pos)
        {
            break;
        }
        double r2 = princess_pos / dragon_speed + f;

        princess_pos += r2 * princess_speed;
        ++nr_bijoux;
    }

    cout << nr_bijoux;
}
