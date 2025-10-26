#include <iostream>
using namespace std;
unsigned long long int n, a, b, c, d, e, f, g, h, i, j, q, r;  // 1 <= n <= pow(10, 9)

int main()
{
    cin >> n;
    a = n/1000000000;
    b = (n%1000000000)/100000000;
    c = (n%100000000)/10000000;
    d = (n%10000000)/1000000;
    e = (n%1000000)/100000;
    f = (n%100000)/10000;
    g = (n%10000)/1000;
    h = (n%1000)/100;
    i = (n%100)/10;
    j = n%10;
    if (a == 2) q += 1;
    if (a == 3) r += 1;
    if (b == 2) q += 1;
    if (b == 3) r += 1;
    if (c == 2) q += 1;
    if (c == 3) r += 1;
    if (d == 2) q += 1;
    if (d == 3) r += 1;
    if (e == 2) q += 1;
    if (e == 3) r += 1;
    if (f == 2) q += 1;
    if (f == 3) r += 1;
    if (g == 2) q += 1;
    if (g == 3) r += 1;
    if (h == 2) q += 1;
    if (h == 3) r += 1;
    if (i == 2) q += 1;
    if (i == 3) r += 1;
    if (j == 2) q += 1;
    if (j == 3) r += 1;
    if (q > r) cout << "2";
    else if (q < r) cout << "3";
    if (q == r) cout << "2" << " " << "3";
    return 0;
}


// ID: #942.
