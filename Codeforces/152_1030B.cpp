#include <iostream>
#include <cmath>
using namespace std;
using CIAMP = const int&;
using CDAMP = const double&;
CDAMP EPS = 1e-7;


// Compares two real numbers.
inline bool real_is_equal(CDAMP a, CDAMP b)
{
    return fabs(a - b) <= EPS;
}


inline int sq(CIAMP a)
{
    return a * a;
}


inline double dist(CIAMP x1, CIAMP y1, CIAMP x2, CIAMP y2)
{
    return sqrt(sq(x1 - x2) + sq(y1 - y2));
}


inline double get_rect_area(CDAMP a, CDAMP b)
{
    return a * b;
}


inline double get_triang_area(CIAMP x1, CIAMP y1, CIAMP x2, CIAMP y2, CIAMP x3, CIAMP y3)
{
    // Determinant formula.
    return fabs((x1 * (y2 - y3) + x2 * (y3 - y1) + x3 * (y1 - y2)) / 2.0);
}


int main()
{
    cin.sync_with_stdio(0);

    int n, d, m;
    cin >> n >> d >> m;

    // Where 'side1' and 'side2' are *NOT* parallel.
    double side1 = dist(0, d, d, 0), side2 = dist(0, d, n - d, n);
    double rect_area = get_rect_area(side1, side2);

    while (m--)
    {
        int x, y;
        double A1, A2, A3, A4;
        cin >> x >> y;
        
        A1 = get_triang_area(x, y, 0, d, d, 0);
        A2 = get_triang_area(x, y, 0, d, n - d, n);
        A3 = get_triang_area(x, y, n - d, n, n, n - d);
        A4 = get_triang_area(x, y, n, n - d, d, 0);

        if (real_is_equal(A1 + A2 + A3 + A4, rect_area))
        {
            cout << "yEs\n";
        }
        else
        {
            cout << "nO\n";
        }
    }
}
