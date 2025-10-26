#include <iostream>
using namespace std;
/* 0 <= h1, h2 <= 23;
 * 0 <= m1, m2 <= 59;
 * 0 <= x <= pow(10, 4);
 */
int h1, h2, m1, m2, x;

int main()
{
    cin >> h1 >> m1 >> x;
    h2 = h1 + x / 60;
    m2 = m1 + x % 60;
    if (m2 >= 60)
    {
        h2 = h2 + 1;
        m2 = m2 - 60;
    }
    if (h2 >= 24) h2 = h2 % 24;
    cout << h2 << " " << m2;
    return 0;
}


// ID: #460.
