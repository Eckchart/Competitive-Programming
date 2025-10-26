#include <iostream>
int n, i;  // -2.147.483.648 <= n <= 2.147.483.647

int main()
{
    std::cin >> n;
    // make the first bit that is 0, from right to left, 1,
    // and those that are after it (i.e. that are to the
    // right of it) 0, IF there are any to the right of it.
    for (i = 1; n & i; i <<= 1);
    std::cout << (n ^ ((i << 1) - 1));
}


// ID: #2799.