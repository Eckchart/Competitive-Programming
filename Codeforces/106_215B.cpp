#include <iostream>
#include <algorithm>
#include <iomanip>
#include <cmath>
using namespace std;


inline double sq(const short &n)
{
    return n * n;
}


int main()
{
    cin.sync_with_stdio(0);

    short n;
    cin >> n;

    double r1 = 0, p1 = 0, p2 = 5E3;
    for (short i = 0; i < n; ++i)
    {
        double x;
        cin >> x;

        r1 = max(r1, x);
    }
    
    short m;
    cin >> m;

    for (short i = 0; i < m; ++i)
    {
        double y;
        cin >> y;

        p1 = max(p1, y);
    }

    short k;
    cin >> k;

    for (short i = 0; i < k; ++i)
    {
        double z;
        cin >> z;

        p2 = min(p2, z);
    }

    double A, B;
    cin >> A >> B;

    cout << setprecision(6) << fixed << sqrt((p1 * B * sq(r1)) / (B * p1 + A * p2));
}
