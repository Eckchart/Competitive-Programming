#include <fstream>
using US = unsigned short;
using ULL = unsigned long long;
/* 1 <= A, B <= 2.000.000.000;
 * 1 <= C <= 50.000.
 */
ULL A, B;
US C;


ULL mod_exp(ULL base, ULL exponent, US modulus /* <<-- this does not pose any problems*/)
{
    if (modulus == 1)
    {
        return 0;
    }
    if (exponent == 1)
    {
        return base % modulus;
    }
    else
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
}


int main()
{
    std::ifstream fisierIN("modulo.in");
    fisierIN >> A >> B >> C;

    std::ofstream fisierOUT("modulo.out");
    fisierOUT << mod_exp(A, B, C);
}


// done