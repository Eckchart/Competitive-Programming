#include <ios>
#include <fstream>
#include <vector>
using L = long;
using UL = unsigned long;
/* 1 <= n <= 100.000;
 * 0 < element of the sequence <- 10.000.000.
 */
UL n;
std::vector<UL> elems;


inline bool condition(UL a, UL b, UL c)
{
    // div div, div mult, mult div, mult mult
    if ((b % a == 0 && b % c == 0) || (b % a == 0 && c % b == 0) ||
        (a % b == 0 && b % c == 0) || (a % b == 0 && c % b == 0))
    {
        return true;
    }
    return false;
}


int main()
{
    std::ios_base::sync_with_stdio(false);
    std::ifstream fisierIN("codsecret.in");
    fisierIN.tie(NULL);

    fisierIN >> n;
    for (UL i = 0, nr; i < n; ++i)
    {
        fisierIN >> nr;
        elems.push_back(nr);
    }

    for (L i = 1; i < (L)elems.size() - 1; ++i)
    {
        if (condition(elems[i - 1], elems[i], elems[i + 1]))
        {
            elems.erase(elems.begin() + i - 1, elems.begin() + i + 2);

            i -= 3 - 2 * (i == 1);
        }
    }

    std::ofstream fisierOUT("codsecret.out");
    fisierOUT.tie(NULL);
    if (elems.empty())
    {
        fisierOUT << "Merry Christmas";
    }
    else
    {
        for (const UL &nr : elems)
        {
            fisierOUT << nr << " ";
        }
    }

    return 0;
}


// So logical...


// ID: #1936.