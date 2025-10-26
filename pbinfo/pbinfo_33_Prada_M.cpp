#include <iostream>
using namespace std;
short int HA, HB, D, X;  // 0 <= HA, HB, D, X  <= 1000

int main()
{
    cin >> HA >> HB >> D;
    if (HB > HA)
    {
        swap(HB, HA);
    }
    X = (D * D + (HB * HB - (HA * HA))) / (2 * D);
    cout << abs(X);
    return 0;
}


// ID: #2782.
