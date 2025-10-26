#include <fstream>
typedef unsigned long UL;
/* 0 <= a <= b <= n <= 100.000;
 * 1 <= k <= 5.000.
 */
UL n;
unsigned short k;
UL a, b;
bool sieve[100001];
UL S[100001];


void eratosthenes()
{
    sieve[1] = 1;
    for (UL i = 2; i * i <= n; ++i)
    {
        if (sieve[i] == 0)
        {
            for (UL j = 2; j <= n / i; ++j)
            {
                sieve[i * j] = 1;
            }
        }
    }
}


void construct_partial_sums_vector()
{
    for (UL i = 1; i <= n; ++i)
    {
        S[i] = S[i - 1] + sieve[i];
    }
}


// Basically returns the number of elements in the "devt" sequence
// in the range [i, j].
inline UL seq_sum(UL& i, UL& j)
{
    // Edge cases (even if the test evaluator doesn't 
    // have them in its tests).
    if (b == 0)
    {
        return 0;
    }
    if (a == 0)
    {
        ++a;
    }
    return S[j] - S[i - 1];
}


int main()
{
    std::ifstream fisierIN("devt.in");
    fisierIN >> n >> k;
    eratosthenes();
    construct_partial_sums_vector();
    std::ofstream fisierOUT("devt.out");

    for (unsigned short i = 0; i < k; ++i)
    {
        fisierIN >> a >> b;
        fisierOUT << seq_sum(a, b) << "\n";
    }
}

// Note: in the "devt" (i.e. given) sequence, 0 is *not* included.


// ID: #1394.