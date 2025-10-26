#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;
using D = double;


inline short sq(const short &a)
{
    return a * a;
}


inline D dist(const short &x1, const short &y1, const short &x2, const short &y2)
{
    return sqrt(sq(x2 - x1) + sq(y2 - y1));
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    short n, k;
    short x1, y1, x2, y2;
    cin >> n >> k;
    cin >> x1 >> y1 >> x2 >> y2;
    D res = dist(x1, y1, x2, y2);
    n -= 2;

    while (n--)
    {
        cin >> x1 >> y1;

        res += dist(x1, y1, x2, y2);
        x2 = x1, y2 = y1;
    }

    cout << setprecision(6) << fixed << (res * k) / 50;
}