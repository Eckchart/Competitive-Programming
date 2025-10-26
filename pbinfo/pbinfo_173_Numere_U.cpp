#include <iostream>
/* 1 <= n <= 100;
 * 1 <= nr <= 999.999.999.
 */
unsigned n;
unsigned long nr;
bool non_impossible = false;

int main()
{
    std::cin >> n;
    for (unsigned i = 0; i < n; ++i)
    {
        std::cin >> nr;
        if (!(nr % 2))
        {
            std::cout << nr;
            non_impossible = true;
            break;
        }
    }
    if (!non_impossible)
    {
        std::cout << "IMPOSIBIL";
    }
    return 0;
}


// ID: #339.