#include <iostream>
using namespace std;
unsigned short int k, k1, k2;  // 1 <= k <= 180

int main()
{
    cin >> k;
    k2 = k%10;
    if (1 <= k && k <= 99) k1 = k/10;
    else (k1 = k/10%10);
    if (k%2 != 0)
    {
        unsigned short int q = (k + k - 1)/4 + 10;
        unsigned short int q1 = q/10;
        cout << q1;
    }
    if (k%2 == 0)
    {
        if (k2 == 0)  // (k2 =) k%10.
        {
            // (k1 =) k/100 || k/10%10 (depends on user input).
            if (k1%2 == 0) cout << 9;
            else (cout << 4);
        }
        if (k2 == 2)
        {
            if (k1%2 == 0) cout << 0;
            else (cout << 5);
        }
        if (k2 == 4)
        {
            if (k1%2 == 0) cout << 1;
            else cout << 6;
        }
        if (k2 == 6)
        {
            if (k1%2 == 0) cout << 2;
            else (cout << 7);
        }
        if (k2 == 8)
        {
            if (k1%2 == 0) cout << 3;
            else (cout << 8);
        }
    }
    return 0;
}


// ID: #2752.
