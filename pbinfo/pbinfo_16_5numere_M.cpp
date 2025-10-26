#include <iostream>
#include <algorithm>
using namespace std;
unsigned int a, b, c, d, e;  // 1 <= a, b, c, d, e <= pow(10, 5)

int main()
{
    cin >> a >> b >> c >> d >> e;
    if (min({a, b, c, d, e}) == a)
    {
        if (min({b, c, d, e}) == b) cout << c + d + e;
        else if (min({b, c, d, e}) == c) cout << b + d + e;
        else if (min({b, c, d, e}) == d) cout << b + c + e;
        else if (min({b, c, d, e}) == e) cout << b + c + d;
    }
    else if (min({a, b, c, d, e}) == b)
    {
        if (min({a, c, d, e}) == a) cout << c + d + e;
        else if (min({a, c, d, e}) == c) cout << a + d + e;
        else if (min({a, c, d, e}) == d) cout << a + c + e;
        else if (min({a, c, d, e}) == e) cout << a + c + d;
    }
    else if (min({a, b, c, d, e}) == c)
    {
        if (min({a, b, d, e}) == a) cout << b + d + e;
        else if (min({a, b, d, e}) == b) cout << a + d + e;
        else if (min({a, b, d, e}) == d) cout << a + b + e;
        else if (min({a, b, d, e}) == e) cout << a + b + d;
    }
    else if (min({a, b, c, d, e}) == d)
    {
        if (min({a, b, c, e}) == a) cout << b + c + e;
        else if (min({a, b, c, e}) == b) cout << a + c + e;
        else if (min({a, b, c, e}) == c) cout << a + b + e;
        else if (min({a, b, c, e}) == e) cout << a + b + c;
    }
    else if (min({a, b, c, d, e}) == e)
    {
        if (min({a, b, c, d}) == a) cout << b + c + d;
        else if (min({a, b, c, d}) == b) cout << a + c + d;
        else if (min({a, b, c, d}) == c) cout << a + b + d;
        else if (min({a, b, c, d}) == d) cout << a + b + c;
    }
    return 0;
}


// ID: #559.
