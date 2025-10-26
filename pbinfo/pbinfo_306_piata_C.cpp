#include <fstream>
typedef unsigned short US;
typedef unsigned long UL;
/* 2 <= n <= 40.000;
 * 1 <= iT, jT, iM, jM <= n;
 * iT <= iM;
 * jT <= jM.
 */
US n, iT, jT, iM, jM;
UL res_sum, next_line_sum = 0;


US digit_sum(UL a)
{
    US res_digit_sum = 0;
    while (a)
    {
        res_digit_sum += a % 10;
        a /= 10;
    }
    return res_digit_sum;
}


int main()
{
    std::ifstream fisierIN("piata.in");
    fisierIN >> n >> iT >> jT >> iM >> jM;

    // get sum of first line, firstly
    for (US j = jT; j <= jM; ++j)
    {
        if (j <= iT - 1)
        {
            next_line_sum += digit_sum(n - (iT - 2) + j - 1);
        }
        else
        {
            next_line_sum += digit_sum((j - 1) - (iT - 1) + 1);
        }
    }
    res_sum = next_line_sum;
    
    for (US i = iT; i < iM; ++i)
    {
        // here, we are actually calculating the sum for the next line
        // (i.e. line i + 1), and not current line (i.e. line i), thus
        // we go from current line to second-to-last line, since we also
        // already calculated the sum for the first line.
        if (jM <= i - 1)
        {
            next_line_sum -= digit_sum(n - (i - 2) + jM - 1);
        }
        else
        {
            next_line_sum -= digit_sum((jM - 1) - (i - 1) + 1);
        }
        if (jT <= i)
        {
            // n - i + jT = n - (i - 2) + jT - 1 - 1.
            next_line_sum += digit_sum(n - i + jT);
        }
        else
        {
            next_line_sum += digit_sum((jT - 2) - (i - 1) + 1); 
        }
        res_sum += next_line_sum;
    }

    std::ofstream fisierOUT("piata.out");
    fisierOUT << res_sum;
}


// ID: #2172.