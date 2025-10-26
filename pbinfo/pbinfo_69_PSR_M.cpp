#include <iostream>
/* 1 <= N <= 10.000;
 * 1 <= A <= 100.000;
 * 1 <= R <= 10.000.300.001.
 */
unsigned long long N, A, R, q, i = 0;

int main()
{
    std::cin >> N;
    for (; N > 0; --N)
    {
        std::cin >> A >> R;
        q = A * (A + 1) * (A + 2) * (A + 3) + 1;
        if (R * R == q) ++i;
    }
    std::cout << i;
    return 0;
}


// ID: #3001.