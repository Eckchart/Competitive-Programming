#include <iostream>
#include <math.h>
using namespace std;
/* 1 <= n <= pow(10, 9)
 * 0 <= x <= pow(10, 9)
 */
unsigned long long int n, x1;  // x1 comes from 'x1*(x1 + 1) = n' (where 'x1' is just an arbitrary number).

int main()
{
    cin >> n;
    // The equation: x1*x1 + x1 - n = 0.
    unsigned long long int d = 1 + 4*n;  // 'd' comes from 'delta'.
    x1 = (-1 + sqrt(d))/2;
    if (n == x1*(x1 + 1)) cout << x1 << " " << x1 + 1;
    else (cout << "NU EXISTA");
    return 0;
}


// ID: #481.
