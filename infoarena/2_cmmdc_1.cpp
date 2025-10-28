#include <fstream>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
ULL a, b, cmmdc;  // cmmdc <= 30.000


// Finding out the gcd by using the (recursive) Euclidean algorithm.
LL euclid(const LL &x, const LL &y)
{
    if (y == 0) return x;
    else return euclid(y, x % y);
    return 0;
}


int main()
{
    ifstream fisierIN("cmmdc.in");

    fisierIN >> a >> b;

    cmmdc = euclid(a, b) != 1 ? euclid(a, b) : 0;

    ofstream fisierOUT("cmmdc.out");

    fisierOUT << cmmdc;
}


// done