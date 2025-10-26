#include <fstream>
using ULL = unsigned long long;
ULL modulus = 1999999973;
ULL a, b;  // 2 <= a, b <= 4294967296


ULL mod_exp(ULL base, ULL exponent, ULL modulus)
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
    std::ifstream fisierIN("moka.in");
    fisierIN >> a >> b;
    fisierIN.close();

    std::ofstream fisierOUT("moka.out");
    fisierOUT << mod_exp(a, b, modulus);
    fisierOUT.close();
    return 0;
}


// ID: #2398.