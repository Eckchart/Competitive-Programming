#include <fstream>
#include <math.h>
/* 0 < m, n < 2.000.000.001;
 * all digits of 'n' are non-zero;
 * 'm' and 'n' have the same number of digits.
 */
unsigned long n, m;
unsigned long p, s = 0;  // output variables

int main()
{
    std::ifstream fisierIN("putere.in");
    fisierIN >> m >> n;
    fisierIN.close();
    p = pow(m % 10, n % 10);
    // We could have also just put one condition, since
    // they've always an equal number of digits.
    while (n != 0 && m != 0)
    {
        s += pow(m % 10, n % 10);
        m /= 10, n /= 10;
    }
    std::ofstream fisierOUT("putere.out");
    fisierOUT << p << "\n" << s;
    fisierOUT.close();
    return 0;
}


// ID: #140.