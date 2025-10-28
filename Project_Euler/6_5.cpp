#include <iostream>
unsigned long long limit, s, s_sq;

int main()
{
    limit = 100;
    s = limit * (limit + 1) / 2;  // Sum.
    s_sq = limit * (limit + 1) * (2 * limit + 1) / 6;  // Sum of SQUARES.
    std::cout << "Requested difference is: " << s * s - s_sq;
    return 0; 
}


/*
 * Answer: 25.164.150.
 */
