#include <iostream>
#include <math.h>
using namespace std;
/* n represents the (natural) number
 * of how many numbers are to be given as input.
 * 1 <= n <= 10; all of the numbers will be in
 * the interval [0, 50].
 */
float n, a, b, c, d, e, f, g, h, i, j, k, l, m, o, p, q, r, s, t;

int main()
{
    cin >> n;
    if (n == 10)
    {
        cin >> a >> b >> c >> d >> e >> f >> g >> h >> i >> j;
        k = a*b*c*d*e*f*g*h*i*j;
        k = pow(k, 1/n);
        cout << k;
    }
    if (n == 9)
    {
        cin >> a >> b >> c >> d >> e >> f >> g >> h >> i;
        l = a*b*c*d*e*f*g*h*i;
        l = pow(l, 1/n);
        cout << l;
    }
    if (n == 8)
    {
        cin >> a >> b >> c >> d >> e >> f >> g >> h;
        m = a*b*c*d*e*f*g*h;
        m = pow(m, 1/n);
        cout << m;
    }
    if (n == 7)
    {
        cin >> a >> b >> c >> d >> e >> f >> g;
        t = a*b*c*d*e*f*g;
        t = pow(t, 1/n);
        cout << t;
    }
    if (n == 6)
    {
        cin >> a >> b >> c >> d >> e >> f;
        o = a*b*c*d*e*f;
        o = pow(o, 1/n);
        cout << o;
    }
    if (n == 5)
    {
        cin >> a >> b >> c >> d >> e;
        p = a*b*c*d*e;
        p = pow(p, 1/n);
        cout << p;
    }
    if (n == 4)
    {
        cin >> a >> b >> c >> d;
        q = a*b*c*d;
        q = pow(q, 1/n);
        cout << q;
    }
    if (n == 3)
    {
        cin >> a >> b >> c;
        r = a*b*c;
        r = pow(r, 1/n);
        cout << r;
    }
    if (n == 2)
    {
        cin >> a >> b;
        s = a*b;
        s = pow(s, 1/n);
        cout << s;
    }
    if (n == 1)
    {
        cin >> a;
        cout << a;
    }
    return 0;
}


// ID: #2299.