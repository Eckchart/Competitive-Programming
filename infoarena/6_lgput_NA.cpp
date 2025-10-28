#include <fstream>
using namespace std;
using ULL = unsigned long long;
ULL N, P;  // 2 <= N, P <= 2^32
const ULL &M = 1999999973;


ULL mod_exp(ULL base, ULL exponent, const ULL &modulus = M)
{
    ULL result = 1;
    base %= modulus;
    while (exponent > 0)
    {
        if (exponent % 2 != 0)
        {
            result = (result * base) % modulus;
        }
        exponent >>= 1;
        base = (base * base) % modulus;
    }
    return result;
}


int main()
{
    ifstream fisierIN("lgput.in");

    fisierIN >> N >> P;

    ofstream fisierOUT("lgput.out");

    fisierOUT << mod_exp(N, P, M);
}


// done