#include <fstream>
#include <set>
#include <math.h>
/* C = 1 || C = 2;
 * 3 <= N <= 29;
 * 100 <= X <= 20.000.000.
 */
unsigned N, C;
unsigned long X, nr_digits, smaller = 163, bigger = 812;
unsigned long long result = 1;
bool good;


bool is_prime(unsigned short a)
{
    std::set<unsigned short> one_digit_primes = { 2, 3, 5, 7 };
    if (one_digit_primes.find(a) != one_digit_primes.end())
    {
        return true;
    }
    return false;
}


int main()
{
    std::ifstream fisierIN("numere.in");
    fisierIN >> C;
    if (C == 1)
    {
        fisierIN >> N;
    }
    else
    {
        fisierIN >> X;
    }
    fisierIN.close();
    
    if (C == 1)
    {
        std::ofstream fisierOUT("numere.out");
        for (unsigned i = 0; i < N - 3; ++i)
        {
            result *= 5;
        }
        fisierOUT << result * 9;
        fisierOUT.close();
    }
    else
    {
        nr_digits = floor(log10(X)) + 1;
        for (int q = 1, i = nr_digits - 4; i >= 0; --i)
        {
            if (q % 2)
            {
                smaller *= 10;
                bigger = bigger * 10 + 9;
                q = 0;
            }
            else
            {
                smaller = smaller * 10 + 1;
                bigger = bigger * 10 + 8;
                q = 1;
            }
        }

        if (X < smaller)
        {
            std::ofstream fisierOUT("numere.out");
            fisierOUT << smaller;
            fisierOUT.close();
        }
        else if (X > bigger)
        {
            std::ofstream fisierOUT("numere.out");
            fisierOUT << bigger;
            fisierOUT.close();
        }

        else
        {
            unsigned long aux_smaller = X - 1;
            for (unsigned long i = 1; X - i > smaller; ++i)
            {
                good = true;
                aux_smaller = X - i;
                unsigned cur, last;
                while (aux_smaller >= 1000)
                {
                    last = aux_smaller % 10;
                    aux_smaller /= 10;
                    cur = aux_smaller % 10;
                    if (last % 2 == cur % 2)
                    {
                        good = false;
                        break;
                    }
                }
                // second and third digit (too)
                if (!good || (aux_smaller % 10) % 2 == ((aux_smaller / 10) % 10) % 2)
                {
                    continue;
                }
                if (is_prime(aux_smaller % 10))
                {
                    aux_smaller /= 10;
                    if (sqrt(aux_smaller) == floor(sqrt(aux_smaller)) && aux_smaller != 64)
                    {
                        smaller = X - i;
                        break;
                    }
                }
            }

            unsigned long aux_bigger = X + 1;
            for (unsigned long i = 1; X + i < bigger; ++i)
            {
                good = true;
                aux_bigger = X + i;
                unsigned cur, last;
                while (aux_bigger >= 1000)
                {
                    last = aux_bigger % 10;
                    aux_bigger /= 10;
                    cur = aux_bigger % 10;
                    if (last % 2 == cur % 2)
                    {
                        good = false;
                        break;
                    }
                }
                // second and third digit (too)
                if (!good || (aux_bigger % 10) % 2 == ((aux_bigger / 10) % 10) % 2)
                {
                    continue;
                }
                if (is_prime(aux_bigger % 10))
                {
                    aux_bigger /= 10;
                    if (sqrt(aux_bigger) == floor(sqrt(aux_bigger)) && aux_bigger != 64)
                    {
                        bigger = X + i;
                        break;
                    }
                }
            }

            if (X - smaller <= bigger - X && smaller != X)
            {
                std::ofstream fisierOUT("numere.out");
                fisierOUT << smaller;
                fisierOUT.close();
            }
            else
            {
                std::ofstream fisierOUT("numere.out");
                fisierOUT << bigger;
                fisierOUT.close();
            }
        }
    }
    return 0;
}

// Note: the name of the input/output folders coincides with
// the name of the input/output folders for problem #2897 ('numere26'),
// so I guess you just use the two for both problems.


// ID: #3066.