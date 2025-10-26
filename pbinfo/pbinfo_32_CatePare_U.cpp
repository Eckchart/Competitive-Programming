#include <iostream>
using namespace std;
long long int n, q = 0;  // -999.999 <= n <= 999.999

int main()
{
    n = 1;
    while (n != 0)
    {
        cin >> n;
        if (n%2 == 0 && n != 0) q += 1;
    }
    if (q > 1) cout << q;
    else (cout << "NU EXISTA");
    return 0;
}


// ID: #1261.