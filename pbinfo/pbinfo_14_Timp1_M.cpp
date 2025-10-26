#include <iostream>
using namespace std;
/* 0 <= h1, h2 <= 23;
 * 0 <= m1, m2, y <= 59;
 * 0 <= x <= pow(10, 4);
 */
int h1, h2, m1, m2, y, x;

int main()
{
    cin >> h1 >> m1 >> x >> y;
    x *= 60;
    h2 = h1 + (x + y) / 60;
    m2 = m1 + (x + y) % 60;
    if (m2 >= 60)
    {
        m2 = m2 - 60;
        h2 = h2 + 1;
    }
    if (h2 >= 24) h2 = h2 % 24;
    cout << h2 << " " << m2;
    return 0;
}


// ID: #461.
