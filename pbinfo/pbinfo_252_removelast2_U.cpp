#include <iostream>
int n;  // -32.768 <= n <=  32.767

int main()
{
    std::cin >> n;
    // Since C++ (I reckon) uses two's complement to represent the numbers
    // in binary form, then -4, in this two's complement representation,
    // (in binary, ) is exactly '1111111111111100'. Why? Because 4, in
    // binary two's complement, is '0000000000000100';
    // negation in two's complement is as follows (on this example)
    // (and by negation I mean doing -4, NOT ~4):
    // negate '0000000000000100'; result: '1111111111111011'; add 1;
    // result: '1111111111111100'. Now, notice how the result is 16 bits
    // long; for this problem, our number 'n' is *at most* 16 bits long,
    // so we are fine (if 'n' were longer, we'd just use a bigger
    // number whose two's complement would be 64 bits long).
    // The rest is quite obvious.

    // More logically, we could have
    // n &= (-1 << 2), since -1, in two's complement is: '1111111111111111',
    // and shifting that by 2 gives '1111111111111100', which is -4 in
    // two's complement.
    n &= -4;
    std::cout << n;
}


// ID: #2590.