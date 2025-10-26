#include <iostream>
using namespace std;
unsigned int n, m, q;  // 100 <= n, m <= 999

int main()
{
    q = 0;
    cin >> n >> m;
    unsigned int a = n/100;
    unsigned int b = n/10%10;
    unsigned int c = n%10;
    if (a != 0 && m%a == 0) q = q + 1;
    if (b != 0 && m%b == 0) q = q + 1;
    if (c != 0 && m%c == 0) q = q +1;
    cout << q;
    return 0;
}


// ID: #1310.