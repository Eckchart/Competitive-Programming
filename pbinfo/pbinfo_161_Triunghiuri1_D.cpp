#include <iostream>
#include <algorithm>  // std::sort
/* 1 <= n <= 1.000;
 * 1 <= element of sequence < 1.000.000.
 */
unsigned short n;
unsigned long nr_triangles = 0, V[1001];

int main()
{
    std::cin >> n;
    for (unsigned short i = 1; i <= n; ++i)
    {
        // Index begins at 1, yeet.
        std::cin >> V[i];
    }
    std::sort(V + 1, V + n + 1);
    unsigned short first, sec, third;
    // If n < 3, then simply this whole nested block doesn't execute,
    // and we output `nr_triangles`'s default value, which is 0 and
    // which is the correct value in the case that n < 3 ;)
    for (first = 1; first <= n - 2; ++first)
    {
        for (sec = first + 1; sec <= n - 1; ++sec)
        {
            for (third = sec + 1;
                // all elements are sorted, so we've only one condition to check
                V[first] + V[sec] > V[third] && third <= n; ++third)
                ;

            nr_triangles += third - sec - 1;
        }
    }
    std::cout << nr_triangles;
    return 0;
}


// ID: #661.