#include <iostream>
unsigned long n;  // 1 <= n <= 2.000.000.000
unsigned k;


unsigned long problem(unsigned long q)
{
    unsigned long P = 1;
    // To check if we get digits of 'n' different from 'k';
    // false by default.
    bool dif_digits = false;
    while (q != 0)
    {
        if (q % 10 != k)
        {
            P = P * (q % 10);
            dif_digits = true;
        }
        q /= 10;
    }
    return dif_digits ? P : 0;
}


int main()
{
    std::cin >> n >> k;
    std::cout << problem(n);
    return 0;
}


// ID: #3078.