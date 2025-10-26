#include <iostream>
using namespace std;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    short r1, r2, c1, c2, d1, d2;
    cin >> r1 >> r2 >> c1 >> c2 >> d1 >> d2;

    for (short a = 1, b; a <= 9; ++a)
    {
        b = r1 - a;
        
        if (b > 0 && b < 10)
        {
            for (short c = 1, d; c <= 9; ++c)
            {
                d = r2 - c;
                
                if (a != b && a != c && a != d && b != c && b != d && c != d
                    && a + c == c1 && b + d == c2 && a + d == d1 && b + c == d2
                    && d > 0 && d < 10)
                {
                    cout << a << " " << b << "\n" << c << " " << d;
                    return 0;
                }
            }
        }
    }

    cout << -1;
}
