#include <fstream>
typedef long long LL;
typedef unsigned short US;
typedef unsigned long UL;
UL n;


inline UL get_four_pow(UL a)
{
    UL pow4 = 1;
    while (pow4 <= a)
    {
        pow4 *= 4;
    }
    return pow4 / 4;
}


US solve(UL pos)
{
    US cur_val = 1;
    UL cur_pow4;
    while (pos != 0)
    {
        cur_pow4 = get_four_pow(pos);
        // pos / cur_pow == 1 or pos / cur_pow == 2 signifies whether in the CURRENT
        // sequence which has TOTAL length 'cur_pow4 * 4', we're in its second
        // or third "part" (it's 1/2 instead because we begin indexing from 0).
        if (pos / cur_pow4 == 1 || pos / cur_pow4 == 2)
        {
            // Note: cur_val = 3 ^ val also (coincidentally, I reckon) works!
            cur_val = 3 - cur_val;
        }
        pos %= cur_pow4;
    }
    return cur_val;
}


int main()
{
    std::ifstream fisierIN("extindere.in");
    fisierIN >> n;

    std::ofstream fisierOUT("extindere.out");
    // 'n - 1' and not 'n' because we index from 0.
    fisierOUT << solve(n - 1);
}


// ID: #2202.