#include <fstream>
#include <ios>
#include <cmath>
// these don't work on the site, since, I guess,
// they're a C++xy feature, where x = {1, 2}, and
// y = {4, 7}, {0}, respectively.
// using US = unsigned short;
// using L = long;
// using UL = unsigned long;
typedef unsigned short US;
typedef long L;
typedef unsigned long UL;
UL n, a;
US cur_digit;
L tot_sum;


inline bool is_perf_sq(UL p)
{
    return sqrt(p) == floor(sqrt(p));
}


inline US get_ctrl_digit(UL q)
{
    return q % 9 == 0 ? 9 : q % 9;
}


inline void update_cur_digit()
{
    cur_digit = get_ctrl_digit(cur_digit + 1);
}


int main()
{
    std::ios_base::sync_with_stdio(false);
    std::ifstream fisierIN("joc.in");
    fisierIN.tie(NULL);

    fisierIN >> n >> a;

    cur_digit = get_ctrl_digit(a);
    
    for (UL i = 1; i <= n; ++i)
    {
        if (!is_perf_sq(i))
        {
            tot_sum += cur_digit;
        }
        else
        {
            tot_sum += -cur_digit;
        }
        update_cur_digit();
    }
    
    std::ofstream fisierOUT("joc.out");
    fisierOUT.tie(NULL);
    fisierOUT << tot_sum;
}


// done
