#include <iostream>
#include <math.h>
unsigned long long n, q;  // 1 <= n <= 10.000.000
double a1;

int main()
{
    std::cin >> n;
    /* The most possible number of elements would be if
     * the terms were to begin from 1, and since we know
     * that, if the terms begin from 1 and have a common
     * ratio of 1, their sum will be '1/2 * q * (q + 1)',
     * where 'q' is the (total) number of terms. If the
     * terms don't begin from 1, it is quite easy to see
     * that, the further they are from 1, the bigger the
     * sum gets, requiring fewer and fewer terms to get
     * to (or surpass) 'n', since they're pretty big
     * themselves individually (e.g. if the first one is
     * exactly a third of 'n', 'q' can be at most 2,
     * which isn't hard to show or see why).
     */ 
    // We also begin from 2 because otherwise, we would
    // get 'a1' be 'n' itself, but we need at LEAST 2
    // consecutive terms.
    for (q = 2; (q * (q + 1)) / 2 <= n; ++q)
    {
        /* Putting 'double' (for both the numerator and the denominator
         * so that we (correctly) obtain a rational number whenever
         * that fraction yields one. If we hadn't done that, we would've
         * just got it as a rounded integer. Also, if we had put just a single
         * 'double' (wrapping the entire expression), we would still
         * (incorrectly) get integers, since the division had already been
         * done, which is we need 2 for the denominator and numerator.
         */
        // By the way, I've got this formula by basically working
        // out the sum-of-arithmetic-progressions formula using what
        // has been given to us.   
        a1 = double((2 * n - q * (q - 1))) / double((2 * q));
        // If 'a1' is a(n) [positive] integer.
        if (a1 == floor(a1))
        {
            // So that we won't get shown something like '2e06' instead of
            // 2000000, which is how it'd be if we left it be 'double'.
            unsigned long long a1_ULL_form = a1;
            for (unsigned long long i = 0; i < q; ++i)
            {
                std::cout << a1_ULL_form + i << " ";
            }
            std::cout << "\n";
        }
    }
    return 0;
}


// ID: #352.