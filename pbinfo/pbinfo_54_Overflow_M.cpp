#include <iostream>
#include <math.h>
#include <algorithm>
using namespace std;
unsigned long long int n, q, w;  // 1 <= n <= 100.000

int main()
{
    cin >> n;
    while (n > 0)
    {
        cin >> q >> w;
        unsigned long long int z = q*w;
        if (q != 0 && w != 0)
        {
            unsigned long long int diff = z/max(q, w);
            if (min(q, w) > diff) cout << "Overflow!\n";
            else cout << z << "\n";
        }
        else cout << 0 << "\n";
        n -= 1;
    }
    return 0;
}


// ID: #555.