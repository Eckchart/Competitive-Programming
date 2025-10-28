// Implementation of the (simple) Euclidean algorithm in C++.
#include <iostream>
using ULL = unsigned long long;


// Recursive form:
ULL euclid_rec(ULL x, ULL y)
{
    if (y == 0) return x;
    else return euclid_rec(y, x % y);
    return 0;
}


// Non-recursive form:
ULL euclid(ULL x, ULL y)
{
    ULL z;
    while (y)  // i.e. while (y != 0)
    {
        z = x % y;
        x = y;
        y = z;
    }
    return x;
}
