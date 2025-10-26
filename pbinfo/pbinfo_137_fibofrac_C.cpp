#include <fstream>
#include <math.h>
/* 0 < N < 1.000.000, for tests totaling 100 points;
 * 0 <= F < 2^63, F being the nr of distinct proper fractions;
 * two fractions a/b and c/d are distinct if EITHER or BOTH
 * of the following are true: 1. a != c, 2. b != d.
 */
unsigned long N;
unsigned long long F;


// Checks if a number 'x' is a perfect square.
bool is_perf_sq(unsigned long long x)
{
    return (sqrt(x) == floor(sqrt(x)));
}


// A number is a Fibonacci number iff one, or both of,
// '(5*n*n + 4)' or '(5*n*n - 4)' is a perfect square.
// Source: you can find it on wiki ;)
bool is_fib_nr(unsigned long long n)
{
    return is_perf_sq(5 * n * n + 4) || is_perf_sq(5 * n * n - 4);
}


int main()
{
    std::ifstream fisierIN("fibofrac.in");
    fisierIN >> N;
    return 0;
}