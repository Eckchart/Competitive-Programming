#include <iostream>
const unsigned long long mod = 10234573;
// the modular inverse of 6, (with the) modulo '10234573'.
const unsigned long long mod_inverse = 8528811;
unsigned long long N, S;  // 1 <= N <= 2.000.000.000


int main()
{
    std::cin >> N;
    S = ((((N * (N + 1)) % mod * (2 * N + 1)) % mod) * mod_inverse) % mod;
    std::cout << S;
    return 0;
}


// ID: #1212.