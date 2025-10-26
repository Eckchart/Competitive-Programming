#include <fstream>
#include <algorithm>
/* 4 <= N <= 1.000;
 * 1 <= nr <= 10.000;
 */
using US = unsigned short;
using ULL = unsigned long long;
US N;
// this needs to be ULL because we may get to a case wherein
// we have 3 consecutive numbers which are 10^4, in which case
// we'll have to do 10^4 * 10^4 * 10^4 = 10^12, for which we need
// at least a long long type.
ULL cur_sum, max_sum, nrs[1000];


int main()
{
    std::ifstream fisierIN("expresie8.in");
    fisierIN >> N;
    for (US i = 0; i < N; ++i)
    {
        fisierIN >> nrs[i];
        cur_sum += nrs[i];
    }
    fisierIN.close();

    // consecutive numbers::
    for (US i = 0; i < N - 2; ++i)
    {
        cur_sum -= nrs[i] + nrs[i + 1] + nrs[i + 2];
        max_sum = std::max(max_sum, cur_sum + nrs[i] * nrs[i + 1] * nrs[i + 2]);
        cur_sum += nrs[i] + nrs[i + 1] + nrs[i + 2];
    }
    // cur_sum should remain the same when we get here.

    // non-consecutive numbers::
    for (US i = 0; i < N - 3; ++i)
    {
        cur_sum -= nrs[i] + nrs[i + 1];
        for (US j = i + 2; j < N - 1; ++j)
        {
            cur_sum -= nrs[j] + nrs[j + 1];
            max_sum = std::max(max_sum, cur_sum + nrs[i] * nrs[i + 1] + nrs[j] * nrs[j + 1]);
            cur_sum += nrs[j] + nrs[j + 1];
        }
        cur_sum += nrs[i] + nrs[i + 1];
    }
    // cur_sum should remain the same when we get here.
    
    std::ofstream fisierOUT("expresie8.out");
    fisierOUT << max_sum;
    fisierOUT.close();
    return 0;
}


// ID: #1096.