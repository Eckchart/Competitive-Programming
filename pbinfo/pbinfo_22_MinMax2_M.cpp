#include <iostream>
#include <algorithm>
using namespace std;
unsigned int a, b, q, r, s, t;  // 100 <= a, b <= 999

int main()
{
    cin >> a >> b;

    unsigned int x = a/100;
    unsigned int y = (a%100)/10;
    unsigned int z = a%10;

    unsigned int c = b/100;
    unsigned int d = (b%100)/10;
    unsigned int e = b%10;

    s = min({x, y, z});
    t = min({c, d, e});

    q = max({x, y, z});
    r = max({c, d, e});

    if (q >= r) cout << q << r << " ";
    if (q < r) cout << r << q << " ";
    if (s < t && y != 0 && z != 0 && d != 0 && e != 0) cout << s << t;
    if (s >= t && y != 0 && z != 0 && d != 0 && e != 0) cout << t << s;
    if (s == 0 && d != 0 && e != 0)
    {
        if (s == y)
        {
            if (x < c && x < d && x < e && x < z && z != 0) cout << x << t;
            else if (z < c && z < d && z < e && z < x && z != 0) cout << z << t;
        }
        if (s == z)
        {
            if (x < c && x < d && x < e && x < y && y != 0) cout << x << t;
            else if (y < c && y < d && y < e && y < x && y != 0) cout << y << t;
        }
        else if (not(x < c && x < d && x < e && x < z && z != 0) && not(z < c && z < d && z < e && z < x && z != 0)
        && not(x < c && x < d && x < e && x < y && y != 0) && not(y < c && y < d && y < e && y < x && y != 0))
        {
            cout << t << s;
        }
    }
    if (t == 0 && y != 0 && z != 0)
    {
        if (t == d)
        {
            if (c < x && c < y && c < z && c < e && e != 0) cout << c << s;
            else if (e < x && e < y && e < z && e < c && e != 0) cout << e << s;
        }
        if (t == e)
        {
            if (c < x && c < y && c < z && c < d && d != 0) cout << c << s;
            else if (d < x && d < y && d < z && d < c && d != 0) cout << d << s;
        }
        else if (not(c < x && c < y && c < z && c < e && e != 0) && not(e < x && e < y && e < z && e < c && e != 0)
        && not(c < x && c < y && c < z && c < d && d != 0) && not(d < x && d < y && d < z && d < c && d != 0))
        {
            cout << s << t;
        }
    }
    if (y == 0 && z == 0 && d != 0 && e != 0)
    {
        if (x < c && x < d && x < e) cout << x << t;
        else if (not(x < c && x < d && x < e)) cout << t << s;
    }
    if (d == 0 && e == 0 && y != 0 && z != 0)
    {
        if (c < x && c < y && c < z) cout << c << s;
        else if (not(x < c && x < d && x < e)) cout << s << t;
    }
    if ((y == 0 && d == 0) || (y == 0 && e == 0) || (z == 0 && d == 0) || (z == 0 && e == 0))
    {
        if (y == 0 && z == 0 && d == 0 && e == 0)
        {
            if (x <= c) cout << x << 0;
            else (cout << c << 0);
        }
        if (y == 0 && d == 0 && z != 0 && e != 0)
        {
            if (x <= z && x <= c && x <= e) cout << x << 0;
            if (z < x && z <= c && z <= e) cout << z << 0;
            if (c < x && c < z && c <= e) cout << c << 0;
            if (e < x && e < c && e < z) cout << e << 0;
        }
        if (y == 0 && e == 0 && z != 0 && d != 0)
        {
            if (x <= z && x <= c && x <= d) cout << x << 0;
            if (z < x && z <= c && z <= d) cout << z << 0;
            if (c < x && c < z && c <= d) cout << c << 0;
            if (d < x && d < z && d < c) cout << d << 0;
        }
        if (z == 0 && d == 0 && y != 0 && e != 0)
        {
            if (x <= y && x <= c && x <= e) cout << x << 0;
            if (y < x && y <= c && y <= e) cout << y << 0;
            if (c < x && c < y && c <= e) cout << c << 0;
            if (e < x && e < y && e < c) cout << e << 0;
        }
        if (z == 0 && e == 0 && y != 0 && d != 0)
        {
            if (x <= y && x <= c && x <= d) cout << x << 0;
            if (y < x && y <= c && y <= d) cout << y << 0;
            if (c < x && c < y && c <= d) cout << c << 0;
            if (d < x && d < y && d < c) cout << d << 0;
        }
        if (y == 0 && z == 0 && d == 0 && e != 0)
        {
            if (x <= c && x <= e) cout << x << 0;
            if (c < x && c <= e) cout << c << 0;
            if (e < x && e < c) cout << e << 0;
        }
        if (y == 0 && z == 0 && e == 0 && d != 0)
        {
            if (x <= c && x <= d) cout << x << 0;
            if (c < x && c <= d) cout << c << 0;
            if (d < x && d < c) cout << d << 0;
        }
        if (d == 0 && e == 0 && y == 0 && z != 0)
        {
            if (x <= z && x <= c) cout << x << 0;
            if (z < x && z <= c) cout << z << 0;
            if (c < x && c < z) cout << c << 0;
        }
        if (d == 0 && e == 0 && z == 0 && y != 0)
        {
            if (x <= y && x <= c) cout << x << 0;
            if (y < x && y <= c) cout << y << 0;
            if (c < x && c < y) cout << c << 0;
        }
    }
    return 0;
}


// ID: #2694.