#include <iostream>
#include <algorithm>
using namespace std;
unsigned long long int a, b, c;  // 0 <= a, b, c <= 1.000

int main()
{
    unsigned long long int R;  // 'R' is an 'output' variable.
    cin >> a >> b >> c;
    unsigned long long int x = max({a, b, c});
    unsigned long long int y = min({a, b, c});
    if (a != 0 || b != 0 || c != 0)
    {
        if (a != b && b != c && a != c)
        {
            if (a > y && a < x) R = x*a + y;
            if (b > y && b < x) R = x*b + y;
            if (c > y && c < x) R = x*c + y;
        }
       if (a == b || a == c || b == c)
        {
            if (a == b && a > c) R = a*b + c;
            if (a == b && a < c) R = c*a + b;
            if (a == c && a > b) R = a*c + b;
            if (a == c && a < b) R = b*a + c;
            if (b == c && b > a) R = b*c + a;
            if (b == c && b < a) R = a*b + c;
        }
        if (a == b && a == c && b == c) R = a*b + c;
    }
    if (a == 0 || b == 0 || c == 0)
    {
        if (a == 0 && b != 0 && c != 0) R = b*c;
        if (a == 0 && b == 0 && c != 0) R = c;
        if (a == 0 && b != 0 && c == 0) R = b;
        if (b == 0 && a != 0 && c != 0) R = a*c;
        if (b == 0 && a == 0 && c != 0) R = c;
        if (b == 0 && a != 0 && c == 0) R = a;
        if (c == 0 && b != 0 && a != 0) R = a*b;
        if (c == 0 && b == 0 && a != 0) R = a;
        if (c == 0 && b != 0 && a == 0) R = b;
    }
    cout << R;
    return 0;
}


// ID: #793.