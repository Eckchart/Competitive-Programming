#include <iostream>
#include <math.h>
unsigned long n, m, a;  // 1 <= n, m, a <= 10^9
// We need unsigned long long since, otherwise, for example,
// for input 1000000000 1000000000 2, if S would be of type
// unsigned long, we'd get the result (or something like that),
// when the actual output should be 250.000.000.000.000.000 (25 * 10^16).
unsigned long long S;


int main()
{
    std::cin >> n >> m >> a;
    // length
    S = m % a ? (m / a) + 1 : m / a;
    // width
    S *= n % a ? (n / a) + 1 : n / a;
    std::cout << S << "\n";

    return 0;
}


// Note: You can also just do std::cout << (unsigned long long)(ceil(m/a) * ceil(n/a)), 
// since it's the same thing (you have to convert that result to an integer type, because
// the ceil function returns a double type, so yeah, have to be careful).
