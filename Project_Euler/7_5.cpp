#include <iostream>
#include <cmath>

bool is_prime(unsigned long long int a)
{
    if (a == 2)
        return true;
    else if (a % 2 == 0 || a % 3 == 0 || a < 2)
        return false;
    else if (a < 10)
        return true;
    else
    {
        unsigned long long i = 5;
        while (i <= floor(sqrt(a)))
        {
            if (a % i == 0 || a % (i + 2) == 0)
                return false;
            i += 6;
        }
        return true;
    }
}


int main()
{
    /* 'current_index_of_prime' is 2 because I've already counted 2
     * (it begins counting at 1, not 0, else, if it began counting
     * at one, we would've needed to make 'requested_index_of_prime'
     * be one less than the ACTUAL requested n-th prime).
     */
    unsigned long long current_index_of_prime = 2, requested_prime = 3,
                       requested_index_of_prime = 10001;
    while (current_index_of_prime != requested_index_of_prime)
    {
        if (is_prime(requested_prime))
        {
            ++current_index_of_prime;
            if (current_index_of_prime == requested_index_of_prime)
                break;
        }
        requested_prime += 2;
    }
    std::cout << requested_prime;
    return 0;
}


/*
 * Answer: 104.743.
*/
