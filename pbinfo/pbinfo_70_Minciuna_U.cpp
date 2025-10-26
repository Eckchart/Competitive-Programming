#include <iostream>
unsigned x, y;

int main()
{
    // The smaller number must be divisible by 2;
    // the greater one will then equal to the smaller
    // number + 1, and must thus always be odd.
    std::cin >> x >> y;
    if (x % 2 == 0 && y == x + 1)
        std::cout << "Andrei e mai responsabil";
    else if (y % 2 == 0 && x == y + 1)
        std::cout << "Andrei e mai responsabil";
    else
        std::cout << "minciuna";
    return 0;
}


// ID: #1358.