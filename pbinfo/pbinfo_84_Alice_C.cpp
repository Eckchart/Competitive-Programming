#include <iostream>
#include <math.h>
#include <vector>
#include <algorithm>  // myvector.begin(), myvector.end()
/* 7 <= N <= 10.000;
 * 0 <= K <= 9. 
 */
unsigned short N, K, max_digit, openable_doors = 0, j;
unsigned cur_number, new_number, max_number;  // 10 <= cur_number <= 32.800
std::vector<unsigned> A;


// Returns the highest digit of a number 'n'.
unsigned short highest_digit(unsigned n)
{
    unsigned max_digit = false;
    while (n != 0)
    {
        // first condition is so that 'max_digit' gets an
        // intial value, which is (always) the last digit of 'n'.
        if (!max_digit || n % 10 > max_digit)
            { max_digit = n % 10; }
        n /= 10;
    }
    return max_digit;
}


int main()
{
    std::cin >> N >> K;
    for (unsigned short i = 0; i < N; ++i)
    {
        std::cin >> cur_number;
        max_digit = highest_digit(cur_number);
        new_number = 0;  // Resetting for the next iteration.
        j = 0;  // Resetting for the next iteration.

        // a)
        if (cur_number % 2 == 0)
        {
            if (i == 0 || cur_number > max_number)
                { max_number = cur_number; }
        }

        // (most of) b)
        A.push_back(cur_number);
        while (true)
        {
            new_number += (max_digit - cur_number % 10) * pow(10, j);
            cur_number /= 10;  // Obvious.
            ++j;  // Obvious.
            if (cur_number == 0)
            {
                // i.e. if 'new_number' IS in the vector.
                if ((std::find(A.begin(), A.end(), new_number) != A.end()) || (new_number < 10))
                    { break; }
                A.push_back(new_number);
                cur_number = new_number;
                max_digit = highest_digit(cur_number);
                j = 0;  // Resetting.
                new_number = 0;  // Resetting.
            }
        }

        // Clearing (i.e. destroying) all the elements of the vector.
        // This is important to do not only for optimisation purposes
        // but in case that we are given a number and that number
        // was already added into the vector (it's definitely possible
        // if you think about it for a second).
        A.clear();
        if (new_number == K)
            { ++openable_doors; }
    }
    std::cout << max_number << "\n" << openable_doors;
    return 0;
}


// ID: #979.