#include <iostream>
using namespace std;


int main()
{
    cin.sync_with_stdio(0);

    int a, x, y;
    cin >> a >> x >> y;

    if (y % a == 0)
    {
        cout << "-1";
        return 0;
    }

    if (y < a)
    {
        if (abs(x) >= (a + 1) / 2)
        {
            cout << "-1";
        }
        else
        {
            cout << "1";
        }
    }
    else
    {
        int coeff_of_a = y / a + 1;
        
        if (coeff_of_a % 2)
        {
            if (abs(x) >= a || x == 0)
            {
                cout << "-1";
            }
            else if (x < 0)
            {
                cout << (3 * coeff_of_a) / 2 - 1;
            }
            else
            {
                cout << (3 * coeff_of_a) / 2;
            }
        }
        else
        {
            if (abs(x) >= (a + 1) / 2)
            {
                cout << "-1";
            }
            else
            {
                cout << (3 * coeff_of_a) / 2 - 1;
            }
        }
    }
}