#include <iostream>
constexpr unsigned long MAX_SIZE = 100000;
/* 1 <= n, m <= 100.000;
 * 1 <= element of a set <= 1.000.000.000;
 * there are no duplicate elements per set.
 */
unsigned long n, m, nr, A[MAX_SIZE], B[MAX_SIZE], inter[MAX_SIZE];

int main()
{
    std::cin >> n;
    for (unsigned long i = 0; i < n; ++i)
    {
        std::cin >> A[i];
    }
    std::cin >> m;
    for (unsigned long i = 0; i < m; ++i)
    {
        std::cin >> B[i];
    }
    unsigned long i = 0, j = 0, q = 0;
    // 'n' and 'm' if index begins at 0, 'n + 1' and 'm + 1' if index begins
    // at 1 (in general, 'n + k' and 'm + k' if index begins at 'k' ;p).
    while (i != n && j != m)
    {
        if (A[i] < B[j])
        {
            std::cout << A[i++] << " ";
        }
        else if (B[j] < A[i])
        {
            std::cout << B[j++] << " ";
        }
        else  // A[i] = B[j]
        {
            inter[q++] = A[i++];
            std::cout << B[j++] << " ";
        }
    }
    if (i == n)
    {
        while (j != m)
        {
            std::cout << B[j++] << " ";
        }
    }
    else
    {
        while (i != n)
        {
            std::cout << A[i++] << " ";
        }
    }
    std::cout << "\n";
    for (unsigned long i = 0; i < q; ++i)
    {
        std::cout << inter[i] << " ";
    }
    return 0;
}


// ID: #530.