#include <iostream>  // std::cin, std::cout
#include <math.h>  // floor(), sqrt()
#include <algorithm>  // std::sort
#include <vector>  // std::vector, std::vector.push_back()
unsigned long n;  // 1 <= n <= 1.000.000.000


// Returns a vector containing the divisors of a number 'a'.
std::vector<unsigned long> divisors(unsigned long a)
{
    std::vector<unsigned long> divs;
    divs.push_back(1);
    if (a == 4)
    {
        divs.push_back(2);
    }
    // If a = 2, we get two 1's and two 2's (instead of one of each).
    // Taken care of a = 4 above.
    else if (a % 2 == 0 && a != 2)
    {
        divs.push_back(2);
        divs.push_back(a / 2);
    }
    // This 'for' only calculates the non-trivial divisors of the number,
    // by the way.
    for (unsigned long factor = 3; factor <= floor(sqrt(a)); ++factor)
    {
        if (a % factor == 0)
        {
            divs.push_back(factor);
            // so that we don't add that particular factor twice,
            // but that we do that to the number's other divisors
            // that aren't the square root of the number...
            if (factor * factor != a)
            {
                divs.push_back(a / factor);
            }
        }
    }
    std::sort(divs.begin(), divs.end());
    // Also adding the 2nd non-trivial divisor, since we need it.
    // It doesn't matter whether we do this before or after sorting.
    // If a is 1, we don't add it, since that would mean doing it twice,
    // because we've already done that above.
    if (a != 1)
    {
        divs.push_back(a);
    }
    return divs;
}


int main()
{
    std::cin >> n;
    std::vector<unsigned long>
        factors = divisors(n),
        // We can't also include by default factors[1] in req_factors
        // because if n is 1, we get an out of range (of vector) error.
        req_factors{ factors[0] };
    for (unsigned long i = 1, j = 1; i < factors.size(); ++i)
    {
        if (factors[i] % req_factors[j - 1] == 0)
        {
            req_factors.push_back(factors[i]);
            ++j;
        }
    }
    for (unsigned long factor : req_factors)
    {
        std::cout << factor << " ";
    }
    return 0;
}


// ID: #570.