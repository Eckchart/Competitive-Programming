#include <iostream>
unsigned a, b, c, d;  // 1 <= a, b, c, d <= 10.000


// Recursive form of Euclid's algorithm.
unsigned euclid_rec(unsigned x, unsigned y)
{
    if (y == 0)
    {
        return x;
    }
    return euclid_rec(y, x % y);
}


int main()
{
    std::cin >> a >> b >> c >> d;
    if (a >= (double) (b * c) / d)
    {
        std::cout << a / euclid_rec(a, b) << " " << b / euclid_rec(a, b);
    }
    else
    {
        std::cout << c / euclid_rec(c, d) << " " << d / euclid_rec(c, d);
    }
    return 0;
}



// ID: #923.