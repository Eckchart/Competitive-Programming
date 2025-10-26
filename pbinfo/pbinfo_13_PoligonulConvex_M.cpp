#include <iostream>
using namespace std;
/* n = nr of sides of a convex polygon;
 * d = nr of all the diagonals;
 * sdai = *s*um *o*f all the *i*nterior *a*ngles.
 */
unsigned long long int n, d, soia;  // 0 <= n <= pow(2, 64)

int main()
{
    cin >> n;
    d = (n * (n - 3)) / 2;
    soia = (n - 2) * 180;
    cout << d << endl << soia;
    return 0;
}


// ID: #1807.
