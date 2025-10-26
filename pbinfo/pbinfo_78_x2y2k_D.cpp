#include <iostream>
#include <math.h>
unsigned long long k;  // 2 <= k <= 1.000.000.000
double x, y;

int main()
{
    std::cin >> k;
    for (x = 1; x <= sqrt(k); ++x)
    {
        y = sqrt(k - x * x);
        // (i.e. if y is an integer)
        if (y == floor(y))
        { 
            if (x > y)
                { break; }
            std::cout << x << " " << y << "\n";
        }
    }
    return 0;
}


// ID: #285.
