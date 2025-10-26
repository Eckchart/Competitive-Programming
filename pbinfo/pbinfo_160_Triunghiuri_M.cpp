#include <iostream>
/* 1 <= n <= 100;
 * 1 <= element of the sequence <= 1.000.000;
 */
unsigned long n, first, sec, third, nr_triangles = 0;
unsigned long V[100];


// Checks if three positive integers CAN form a triangle.
bool is_triangle(unsigned long a, unsigned long b, unsigned long c)
{
    if (a + b > c && a + c > b && b + c > a)
    {
        return true;
    }
    return false;
}


int main()
{
    std::cin >> n;
    for (unsigned i = 0; i < n; ++i)
    {
        std::cin >> V[i];
    }
    // If n < 3, then simply this whole nested block doesn't execute,
    // and we output `nr_triangles`'s default value, which is 0 and
    // which is the correct value in the case that n < 3 ;)
    for (first = 0; first < n - 2; ++first)
    {
        for (sec = first + 1; sec < n - 1; ++sec)
        {
            for (third = sec + 1; third < n; ++third)
            {
                if (is_triangle(V[first], V[sec], V[third]))
                {
                    ++nr_triangles;
                }
            }
        }
    }
    std::cout << nr_triangles;
    return 0;
}


// ID: #660.