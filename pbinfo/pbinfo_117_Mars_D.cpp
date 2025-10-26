#include <iostream>
/* 1 <= n, m <= 200.000;
 * 1 <= s <= d <= n;
 * -1.000 <= X <= 1.000.
 */
unsigned long n, m, s, d;
int X;
// This will have n + 1 elements.
long A[200001];

int main()
{
    std::cin >> n >> m;

    for (unsigned long i = 0; i < m; ++i)
    {
        std::cin >> s >> d >> X;
        A[s] += X;
        A[d + 1] -= X;
    }

    // Since the zero-th element gets ignored, and since a consequence
    // of that is the fact the the 1st element will remain the same,
    // we begin with 'i' from 2.
    for (unsigned long i = 2; i <= n; ++i)
    {
        A[i] += A[i - 1];
    }
    // We don't begin with 'i' from 0 because 's' and 'd' are both always
    // greater or equal to 1, so the zero-th element gets ignored.
    for (unsigned long i = 1; i <= n; ++i)
    {
        std::cout << A[i] << " ";
    }
    return 0;
}


// ID: #1512.