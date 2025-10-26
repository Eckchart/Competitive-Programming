#include <iostream>
/* -2.147.483.648 <= n <= 2.147.483.647;
 * 1 <= k <= 30.
 */
int n;
unsigned short k;

int main()
{
    std::cin >> n >> k;
    unsigned mask = (1 << k) - 1;
    std::cout << (n & mask);
}


// ID: #2585.