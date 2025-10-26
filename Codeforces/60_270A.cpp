#include <iostream>
#include <cmath>
using namespace std;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    short t;
    cin >> t;

    while (t--)
    {
        short x;
        cin >> x;

        if ((2 * x) % (180 - x) == 0)
        {
            puts("YES");
        }
        else
        {
            puts("NO");
        }
    }
}
