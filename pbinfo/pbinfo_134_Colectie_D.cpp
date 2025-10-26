#include <fstream>
#include <bitset>
constexpr long MAX_NR = 9000000;
/* 1 <= n <= 9.000.000;
 * 1 <= nr <= n;
 */ 
long n, nr, non_dup_nrs = 0;
// '+ 1' because 'nr' can't be 0.
std::bitset<MAX_NR + 1> first, sec;

int main()
{
    std::ifstream fisierIN("colectie.in");
    fisierIN >> n;
    for (long i = 0; i < n; ++i)
    {
        fisierIN >> nr;
        if (first[nr])
        {
            sec[nr] = 1;
        }
        else
        {
            first[nr] = 1;
        }
    }
    // Key part: every given number is lower or equal to n :)
    for (long i = 1; i <= n; ++i)
    {
        if (first[i] && !sec[i])
        {
            ++non_dup_nrs;
        }
    }
    fisierIN.close();
    std::ofstream fisierOUT("colectie.out");
    fisierOUT << non_dup_nrs;
    fisierOUT.close();
    return 0;
}


// ID: #1388.