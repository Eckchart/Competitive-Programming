#include <iostream>
#include <math.h>
unsigned n;  // 1 <= n <= 50
// This can get pretty big, so 'unsigned long long' :)
unsigned long long sum = 0;

int main()
{
    std::cin >> n;
    for (unsigned i = 1; i <= n; ++i)
    {
        // The last term (i.e. the number of '1's is equal to
        // 2^(n - 1), and the next terms are all equal to half
        // of the previous term (or, the second-to-last term is
        // 2^(n - 1 - 1) and so on).
        // '* (n - i + 1)' to get the value itself, not just how many times it appears.
        sum += pow(2, i - 1) * (n - i + 1U);
    }
    std::cout << sum;
    return 0;
}

// Note: 2^(n - 1) numbers, in total.


// ID: #1799.