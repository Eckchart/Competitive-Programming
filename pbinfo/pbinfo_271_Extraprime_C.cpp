#include <fstream>
#include <math.h>
#include <utility>  // std::pair<>
typedef unsigned long UL;
UL a, b;  // 10 < a <= b <= 10.000.000
UL cnt = 0;
bool sieve[10000001];
std::pair<UL, UL> extraprimes = {0, 0};


UL my_pow(UL a, UL b)
{
    unsigned short i = 0;
    for (UL nr = 1; i < b; ++i, a *= nr);
    return a;
}


bool given_cond(UL n)
{
    // the reconstruction doesn't really work for the first digit of the number
    // (i.e. we'd have to do pow(10, -1), according to the "algorithm"...).
    if (sieve[n / 10] == 1)
    {
        return false;
    }
    UL left, right, res_nr;
    for (UL i = 1; i < log10(n) + 1; ++i)
    {
        // Removing the 'i'th digit of the number, and "reconstructing"
        // a new number, using the left and right parts of the number
        // (i.e. the parts to the left and to the right of the removed
        // digit, respectively).
        // Note: the 'i'th digit of the number, in this context, means
        // the digit from right to left, the first such digit being
        // the 0th digit of the number (i.e. having an index of 0),
        // the second one being the 1st digit of the number (i.e. having
        // an index of 1), and so on.
        left = n / my_pow(10, i + 1);
        right = n % my_pow(10, i);
        res_nr = left * my_pow(10, i) + right;
        
        if (sieve[res_nr] == 1)
        {
            return false;
        }
    }
    return true;
}


void eratosthenes()
{
    for (UL i = 2; i <= b; ++i)
    {
        if (sieve[i] == 0)
        {
            for (UL j = 2; j <= b / i; ++j)
            {
                sieve[i * j] = 1;
            }
        }
    }
}


int main()
{
    std::ifstream fisierIN("extraprime.in");
    fisierIN >> a >> b;
    eratosthenes();

    // If 'a' is even, we increment it such that in the 'for', we can
    // increment the counter variable by 2, instead of 1 (because
    // 2 is the only even prime).
    // Note: (the) parentheses are very important...    
    if ((a & 1) == 0)
    {
        ++a;
    }
    for (UL nr = a; nr <= b; nr += 2)
    {
        if (sieve[nr] == 0 && given_cond(nr))
        {
            ++cnt;
            if (extraprimes.first == 0)
            {
                extraprimes.first = nr;
            }
            extraprimes.second = nr;
        }
    }
    std::ofstream fisierOUT("extraprime.out");
    fisierOUT << cnt << "\n";
    fisierOUT << extraprimes.first << "\n" << extraprimes.second;
}

// Note: "Bruteforce" algorithm always better than nothing; in some cases
// it might actually be the most efficient one for the problem (or at least
// efficient enough)!


// ID: #1145.