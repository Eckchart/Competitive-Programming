#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;
const double pi = acos(-1);


inline double sq(double a)
{
    return a * a;
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    double d, h, v, e;
    cin >> d >> h >> v >> e;

    // A volume of 1 cm^3 in a cylinder has height 1 / (pi * sq(d / 2)) (in cm),
    // thus a volume of v cm^3 in a cylinder has height v * 1 / (pi * sq(d / 2)) =
    // = v / (pi * sq(d / 2)) [pretty easy to work all this out, given the formula
    // of the volume of a cylinder (V = pi * (d / 2)^2 * h)].
    double drink_speed = v / (pi * sq(d / 2));

    if (h / (drink_speed - e) >= 0)
    {
        cout << "YES\n";
        cout << setprecision(4) << fixed << h / (drink_speed - e);
    }
    else
    {
        puts("NO");
    }
}