#include <fstream>
#include <cmath>
using UL = unsigned long;
using ULL = unsigned long long;
UL n, x;  // 1 <= x <= n <= 1.000.000.000


UL c()
{
    unsigned i = 1;
    for (; x % 2 == 0; ++i, x /= 2);
    return i;
}


ULL my_pow(ULL a, ULL b)
{
    for (ULL i = 0, nr = a; i < b - 1; ++i, a *= nr);
    return a;
}


int main()
{
    std::ifstream fisierIN("porumb.in");
    fisierIN >> n >> x;
    fisierIN.close();


    std::ofstream fisierOUT("porumb.out");
    // a)
    fisierOUT << (ULL) ceil(n / 2.0) << "\n";
    // b)
    fisierOUT << floor(log(n) / log(2)) + 1 << "\n";
    // c)
    fisierOUT << c() << "\n";
    // d)
    fisierOUT << my_pow(2, floor(log(n) / log(2)));
    fisierOUT.close();
    return 0;
}


// All you have to do in this problem is to fuck with types...


// ID: #1060.