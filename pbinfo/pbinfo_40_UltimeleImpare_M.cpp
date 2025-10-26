#include <iostream>
using namespace std;
/* 1 <= n <= 10.000;
 * the 'n' read numbers
 * will have 9 figures at most.
 */
unsigned int n;

int main()
{
    long long int q, x, y, w;
    x = 0;
    cin >> n;
    while (n != 0)
    {
        cin >> q;
        if (q%2 != 0) x += 1;
        if (q%2 != 0 && x%2 == 0) w = q;
        if (q%2 != 0 && x%2 != 0) y = q;
        n -= 1;
    }

    if (x <= 1) cout << "Numere insuficiente";
    else if (x%2 == 0) cout << y << " " << w;
    else (cout << w << " " << y);
    return 0;
}


// ID: #246.