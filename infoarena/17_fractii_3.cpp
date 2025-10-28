#include <fstream>
unsigned long N;  // 1 <= N <= 1.000.000
unsigned long phi[1000001];
long long S = 1;


// Calculate Euler's Phi function from 1 (inclusive) to n (inclusive). 
// Afterwards, phi[i] will represent phi(i), i.e. the value of the phi
// function for an input number 'i'.
void calc_phi_up_to(unsigned long n)
{
    for (unsigned long i = 1; i <= n; ++i)
    {
        phi[i] = i;
    }

    for (unsigned long p = 2; p <= n; ++p)
    {
        if (phi[p] == p)
        {
            // If we didn't do this, we'd have to begin with i from
            // p (in the next nested 'for'), in order to subtract 1 from
            // phi[p] when p is prime, since, it is rather obvious that
            // when phi[p] = p, and i = p, phi[i] / p = phi[p] / p =
            // = p / p = 1, and therefore phi[i] -= 1; otherwise, we'd
            // just continue as usual.
            phi[p] = p - 1;

            for (unsigned long i = 2 * p; i <= n; i += p)
            {
                // We know that phi[i] = phi[i] * (1 - 1 / p), since
                // we initialised phi[i] with 'i', but that is equivalent
                // to saying phi[i] = phi[i] - phi[i] / p <=>
                // phi[i] -= phi[i] / p.
                // Thus, this is how we update phi[i] every time
                // we encounter a new prime factor of it.
                // Here, we are basically subtracting
                // the number of multiples of p less than
                // or equal to i, p dividing i.
                phi[i] -= (phi[i] / p);
            }
        }
    }
}

int main()
{
    std::ifstream fisierIN("fractii.in");
    fisierIN >> N;
    fisierIN.close();

    calc_phi_up_to(N);
    for (unsigned i = 2; i <= N; ++i)
    {
        S += 2 * phi[i];
    }

    std::ofstream fisierOUT("fractii.out");
    fisierOUT << S;
    fisierOUT.close();
    return 0;
}


/* Note: The above phi function is faster than this version:

void init()
{
    for (int i = 1; i <= N; ++i)
    {
        phi[i] = i - 1;
    }
    for (int i = 2; i <= N; ++i)
    {
        for (int j = 2 * i; j <= N; j += i)
        {
            phi[j] -= phi[i];
        }
    }
}

since ours only executes the nested 'for' for prime `i`'s
(instead of every i), i.e. it kind of uses more ideas from
the Sieve of Eratosthenes algorithm.
*/


// done