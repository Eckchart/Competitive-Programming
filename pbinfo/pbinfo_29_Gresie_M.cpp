#include <iostream>
using namespace std;
unsigned int a, b, d, L, l;  // 1 <= d <= a, b <= 32.000

int main()
{
    cin >> a >> b >> d;
    if (a%d == 0) L = a/d;
    else (L = a/d + 1);
    if (b%d == 0) l = b/d;
    else (l = b/d + 1);
    cout << L * l;
    return 0;
}


// ID: #1309.
