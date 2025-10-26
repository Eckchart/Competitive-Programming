#include <fstream>
#include <algorithm>
using S = short;
using L = long;
using UL = unsigned long;
UL n;
S v[100000];
L res_val, res_start, res_end;


void kadane()
{
    L cur_sum = 0, cur_start = 0;
    res_val = v[0];
    for (UL i = 0; i < n; ++i)
    {
        if (cur_sum < 0)
        {
            cur_start = i;
            cur_sum = 0;
        }
        cur_sum += v[i];
        if (cur_sum > res_val)
        {
            res_val = cur_sum;
            res_start = cur_start;
            res_end = i;
        }
    }
}


int main()
{
    std::ifstream fisierIN("ursulet.in");
    fisierIN >> n;
    for (UL i = 0; i < n; ++i)
    {
        fisierIN >> v[i];
    }
    kadane();

    // get lowest beginning index possible
    for (L i = res_start - 1, val = res_val; i >= 0; --i)
    {
        val += v[i];
        if (val != res_val)
        {
            break;
        }
        --res_start;
    }

    std::ofstream fisierOUT("ursulet.out");
    fisierOUT << res_val << "\n" << ++res_start << " " << ++res_end;
}


// ID: #1804.