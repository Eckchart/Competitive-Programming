#include <iostream>
using namespace std;
/* 1 <= n <= pow(10,9)
 * 0 <= a1 <= pow(10, 9)
 */
unsigned long long int n, a1;  // a1 -> first term of the arithmetic mean.

int main()
{
    cin >> n;
    a1 = n/3 - 1;
    if (n == 3*a1 + 3) cout << a1 << " " << a1 + 1 << " " << a1 + 2;
    else (cout << "NU EXISTA");
    return 0;
}


// ID: #480.
