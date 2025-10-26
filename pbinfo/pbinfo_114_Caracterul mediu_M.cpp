#include <iostream>
unsigned arithmetic_mean = 0, nr_chars = 0;
char cur_char;

int main()
{
    while (cur_char != '.')
    {
        std::cin >> cur_char;
        ++nr_chars;
        arithmetic_mean += cur_char;
    }
    // Also "getting rid" of `.`.
    arithmetic_mean -= '.';
    arithmetic_mean /= nr_chars - 1;
    char resulting_char = arithmetic_mean;
    std::cout << resulting_char;
    return 0;
}


// ID: #2243.