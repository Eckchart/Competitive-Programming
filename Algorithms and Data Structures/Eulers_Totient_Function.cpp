// Taken from here:
// 'https://www.geeksforgeeks.org/eulers-totient-function/'
using UL = unsigned long;
using ULL = unsigned long long;


ULL totient(ULL n)
{
    // Initialise result as n.
    ULL result = n;
    // Consider all prime factors of n and
    // subtract their multiples from 'result'.
    ULL p = 2;
    while (p * p <= n)
    {
        // Check if p is a (prime) factor:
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

    // If n has a prime factor greater than sqrt(n)
    // (there can be at most one such prime factor).
    if (n > 1)
    {
        result -= result / n;
    }
    return result;
}



// Calculating Euler's phi function from 1 (inclusive) to n (inclusive):

const UL n = 1'000'000UL;
// The dimension of this is up to what number you want to calculate
// phi(n), and phi[i] represents phi(i), i.e. the value of the phi
// function for an input number 'i'.
// O(n) in space, from what we said above.
UL phi[n];


// O(n * log(log(n))) time complexity;
// see https://cp-algorithms.com/algebra/phi-function.html
void calc_phi_up_to(UL n) 
{ 
    for (UL i = 1; i <= n; ++i) 
    {
        phi[i] = i;
    }
  
    for (UL p = 2; p <= n; ++p) 
    { 
        if (phi[p] == p) 
        { 
            for (UL i = p; i <= n; i += p) 
            { 
                // Equivalent to saying:
                // phi[i] = phi[i] * ((p - 1) / p), or
                // phi[i] = phi[i] * (1 - 1 / p), or
                // phi[i] = phi[i] - phi[i] / p <=>
                // phi[i] -= phi[i] / p.
                // Here, we are basically subtracting
                // the number of multiples of p less than
                // or equal to i, p dividing i.
                phi[i] -= phi[i] / p;
            } 
        } 
    } 
}
