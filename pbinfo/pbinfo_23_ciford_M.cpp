#include <iostream>
#include <algorithm>
using namespace std;
unsigned int n, x, y, z;  // 100 <= n <= 999

int main()
{
    cin >> n;

    unsigned int a = n/100;
    unsigned int b = (n/10)%10;
    unsigned int c = n%10;

    x = min({a, b, c});
    z = max({a, b, c});

    if ((x == a && z == b) || (x == b && z == a)) y = c;
    if ((x == a && z == c) || (x == c && z == a)) y = b;
    if ((x == b && z == c) || (x == c && z == b)) y = a;
    cout << x << " " << y << " " << z;
    return 0;
}


// ID: #448.
