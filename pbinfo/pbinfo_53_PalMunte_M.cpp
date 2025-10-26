#include <iostream>
using namespace std;

int main()
{
    unsigned short int a = 123454321%10, b = 123454321/10%10, c = 123454321/100%10,
                       d = 123454321/1000%10, e = 123454321/10000%10;
    while (a != 5)
    {
        while (b <= 6)
        {
            while (c <= 7)
            {
                while (d <= 8) 
                {
                    while (e <= 9)
                    {
                        cout << a << b << c << d << e << d << c << b << a << "\n";
                        ++e;
                    }
                    ++d;
                    e = d + 1;
                }
                ++c;
                d = c + 1;
                e = d + 1;
            }
            ++b;
            c = b + 1;
            d = c + 1;
            e = d + 1;
        }
        ++a;
        b = a + 1;
        c = b + 1;
        d = c + 1;
        e = d + 1;
    }
    cout << 567898765;  // Last number.
    return 0;
}


// ID: #1006.