#include <iostream>
#include <iomanip>
#include <cmath>
double r;

int main()
{
    std::cin >> r;
    const double pi = acos(-1);
    std::cout << std::fixed << r * r * pi << " " << 2 * r * pi;
    return 0;
}


// ID: #2889.