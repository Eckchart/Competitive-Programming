#include <iostream>
unsigned short int n, q = 2;

int main()
{
    std::cin >> n;
    while (n > 0)
    {
        std::cout << q << " ";
        q += 2;
        --n;
    }
    return 0;
}


// ID: #330.