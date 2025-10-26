#include <fstream>
#include <math.h>
#include <string.h>  // memset()
typedef unsigned long UL;
const UL MAX_NR = 10000000UL;
/* 1 <= number of numbers <= 10.000;
 * 1 <= nr < 10.000.00.
 */
UL nr, cur_phi_nr, final_nr;
long double min_val_ratio = MAX_NR + 1;


// Check if a number 'a' is a permutation of another number 'b'
// (or vice-versa). O(n) in time, which is the most optimal; source:
// 'https://stackoverflow.com/questions/3219112/checking-whether-two-numbers-are-permutation-of-each-other'
bool is_permutation(UL a, UL b)
{
    if (floor(log10(a)) + 1 != floor(log10(b)) + 1)
    {
        return false;
    }

    short digits[10];
    // you have to manually declare the vector's elements to be 0, every time,
    // since you aren't declaring it globally and so the values of the elements
    // are otherwise U.B..
    memset(digits, 0, sizeof digits);
    while (a != 0)
    {
        ++digits[a % 10], --digits[b % 10];
        a /= 10, b /= 10;
    }
    unsigned short i;
    for (i = 0; digits[i] == 0 && i < 10; ++i);
    if (i == 10)
    {
        return true;
    }
    return false;
}


// Calculating phi(n).
UL totient(UL n)
{
    UL result = n;
    UL p = 2;
    while (p * p <= n)
    {
        if (n % p == 0)
        {
            while (n % p == 0)
            {
                n /= p;
            }
            result -= result / p;
        }
        ++p;
    }

    if (n > 1)
    {
        result -= result / n;
    }
    return result;
}


int main()
{
    std::ifstream fisierIN("permeuler.in");
    // You could also do
    /*
    'while (!fisierIN.eof())
    {
        fisierIN >> nr;
        // code 
    }'
    or something like that, I reckon.
    */
    while (fisierIN >> nr)
    {
        // Current value of euler's totient function for
        // the input number 'nr'.
        cur_phi_nr = totient(nr);
        if (is_permutation(nr, cur_phi_nr) &&
            (long double)nr / cur_phi_nr < min_val_ratio)
        {
            final_nr = nr, min_val_ratio = (long double)nr / cur_phi_nr;
        }
    }

    std::ofstream fisierOUT("permeuler.out");
    fisierOUT << final_nr;
}

// Taken from Project Euler, I think ;d


// ID: #3295.