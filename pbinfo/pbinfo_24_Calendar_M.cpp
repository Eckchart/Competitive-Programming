#include <iostream>
using namespace std;
/* 1800 <= a <= 2.500
 * 0 <= z, l <= 100
 */
unsigned int z, l, a;

int main()
{
    cin >> z >> l >> a;
    if (1800 <= a && a <= 2500)
    {
        if (1 <= l && l <= 12)
        {
            if (1 <= z && z <= 31)
            {
                if (l == 1 || l == 3 || l == 5 || l == 7 || l == 8 || l == 10 || l == 12)
                {
                    if (1 <= z && z <= 31) cout << "DA";
                    else (cout << "NU");
                }
                if (l == 4 || l == 6 || l == 9 || l == 11)
                {
                    if (1 <= z && z <= 30) cout << "DA";
                    else (cout << "NU");
                }
                if (l == 2)
                {
                    if (a%4 == 0)
                    {
                        if (a%100 == 0)
                        {
                            if (a%400 == 0)
                            {
                                if (1 <= z && z <= 29) cout << "DA";
                                else (cout << "NU");
                            }
                            if (1 <= z && z <= 28 && a%400 != 0) cout << "DA";
                            else if (a%400 != 0) cout << "NU";
                        }
                        if (a%100 != 0)
                        {
                            if (1 <= z && z <= 29) cout << "DA";
                            else (cout << "NU");
                        }
                    }
                    else if (a%4 != 0)
                    {
                        if (1 <= z && z <= 28) cout << "DA";
                        else (cout << "NU");
                    }
                }
            }
        }
    }
    if ((a < 1800 || a > 2500 || l < 1 || l > 12 || z < 1 || z > 31) && (l != 2)) cout << "NU";
    if ((a < 1800 || a > 2500 || z < 1 || z > 31) && (l == 2)) cout << "NU";
    return 0;
}


// ID: #454.
