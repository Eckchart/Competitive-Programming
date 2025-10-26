#include <iostream>
using namespace std;
unsigned long long int n, m, P;  // 1 <= n, m <= pow(10, 6)

int main()
{
    cin >> n >> m;
    if (n % 2 == 0 && m % 2 == 0) P = (n / 2) * (m / 2);
    if (n % 2 != 0 && m % 2 != 0) P = (n / 2 + 1) * (m / 2 + 1);
    if (n % 2 != 0 && m % 2 == 0) P = (n / 2 + 1) * (m / 2);
    if (n % 2 == 0 && m % 2 != 0) P = (n / 2) * (m / 2 + 1);
    if (n == 1)
    {
        if (m % 2 != 0) P = m / 2 + 1;
        else (P = m / 2);
    }
    if (m == 1)
    {
        if (n % 2 != 0) P = n / 2 + 1;
        else (P = n / 2);
    }
    if (n == 1 && m == 1) P = 1;
    cout << P;
    return 0;
}


// ID: #2616.

