#include <iostream>
int n;  // -2.147.483.648 <= n <= 2.147.483.647

int main()
{
    std::cin >> n;
    // 'n >> 6' means: have last 3 bits (from left to right) be
    // the 8th, 7th, 6th bit positions of the initial 'n' (respectively,
    // and from left to right).
    // (1 << 3) - 1 is 7, i.e. 111 in base 2, which is called a mask
    // in this case. Doing (n >> 6) & 7 gets us the last 3 bits,
    // from left to right, i.e. the positions 8, 7, and 6,
    // and in the correct order as well.
    std::cout << ((n >> 6) & ((1 << 3) - 1));
}

// Official solution uses same idea.


// ID: #2586.