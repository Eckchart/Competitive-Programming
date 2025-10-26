#include <iostream>
#include <bitset>
/* 1 <= n <= 500.000;
 * 1 <= nr < 1.000.000.000.
 */
unsigned long n, nr;
unsigned short first_nr = 0, sec_nr = 0;
std::bitset<1000> v;


int main()
{
    std::cin >> n;
    for (unsigned long i = 0; i < n; ++i)
    {
        std::cin >> nr;
        if (nr >= 100 && nr <= 999)
        {
            v[nr] = 1;
        }
    }

    for (unsigned i = 999; i >= 100; --i)
    {
        if (!v[i] && !first_nr)
        {
            first_nr = i;
        }
        else if (!v[i])
        {
            sec_nr = i;
        }
        if (first_nr && sec_nr)
        {
            break;
        }
    }

    if (!first_nr || !sec_nr)
    {
        std::cout << "NU EXISTA";
    }
    else
    {
        std::cout << sec_nr << " " << first_nr;
    }
    return 0;
}


// ID: #525.