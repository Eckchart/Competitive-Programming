#include <iostream>
#include <math.h>
#include <vector>
#include <chrono>
auto start_time = std::chrono::steady_clock::now();
unsigned long long bound_nr;
// beginning with 2 by default so that we can later increment by 2.
std::vector<unsigned long long> arr_primes = { 2 };


// Checks if a number is prime:
bool is_prime(unsigned long long int a)
{
    if (a == 2 || a == 3)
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


// only up to primes less than 100.
inline void initialise()
{
    for (unsigned i = 3; i <= 100; i += 2)
    {
        if (is_prime(i))
        {
            arr_primes.push_back(i);
        }
    }
}


unsigned long long problem(unsigned long long bound)
{
    // no need to begin with that power of 2 to log2(bound) anymore, since we
    // have an array of primes.
    unsigned long long resulting_number = 1;
    for (unsigned long long cur_nr : arr_primes)
    {
        if (cur_nr > bound)
        {
            return resulting_number;
        }
        resulting_number *= pow(cur_nr, floor(log10(bound) / log10(cur_nr)));
    }
}


int main()
{
    // initialise the array of primes with primes less than some bound
    // (i.e. add primes to 'arr_primes' less than some bound)
    initialise();
    std::cout << "Enter your bound: ";
    std::cin >> bound_nr;
    std::cout << "The lowest number, divisible by every natural "
                 "number between 1 and " << bound_nr << " is: ";
    std::cout << problem(bound_nr) << "\n";
    auto end_time = std::chrono::steady_clock::now();
    auto diff = end_time - start_time;
    std::cout << "This took " << std::chrono::duration<long double, std::ratio<1, 1>>(diff).count() << " seconds to execute";
    return 0;
}

/*
 * Answer: 232.792.560.
 */
