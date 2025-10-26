#include <iostream>
int n, i;  // -2.147.483.648 <= n <= 2.147.483.647

int main()
{
    std::cin >> n;
    // for (i = 1; !(n & i); i <<= 1);

    // (Obviously) faster (i.e. in O(1) time & space):
    // Basically doing '-n' flips all the bits of 'n' (including those
    // in its two's complement representation), WITH THE EXCEPTION of the
    // MOST SIGNIFICANT ONE, I.E. the right-most bit of 'n', which is 1
    // and NOT 0.
    // Doing n & -n results in a number of the form 10....000, whose
    // length is the number of bits after the MSB, including the MSB,
    // of 'n'.
    // Afterwards, the place of the 1 (i.e. the 1 in the number n & -n)
    // is "aligned" with the MSB of the (initial) n. Since 1 is aligned
    // with the MSB, the bits to the right of 1 (i.e. the MSB) are all 0.
    // We thus basically get a situation like the following:
    // ......1000000...000
    //       1000000...000
    // Doing an xor on that makes the MSB 0, and since 0 ^ 0 is 0,
    // no other bits get changed.
    n ^= n & -n;
    // We can somehow also do:
    // n = n - (n & -n)
    std::cout << n;
}


// ID: #2583.