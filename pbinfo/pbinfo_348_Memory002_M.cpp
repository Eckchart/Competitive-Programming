#include <fstream>
#include <algorithm>
#include <climits>
using namespace std;
using UL = unsigned long;
using ULL = unsigned long long;
UL n, i, nr;
ULL res_min, res_max, cur_res_min, cur_res_max;
UL cur_min = ULONG_MAX, cur_max, ind_min, ind_max;


int main()
{
    ifstream fin("memory002.in");

    fin >> n;
    for (i = 0; i < n; ++i)
    {
        fin >> nr;
        if (nr < cur_min)
        {
            ind_min = i;
            cur_min = nr;
            res_max = cur_res_max + cur_min;
            cur_res_min = 0;  // reset
        }
        if (nr > cur_max)
        {
            ind_max = i;
            cur_max = nr;
            res_min = cur_res_min + cur_max;
            cur_res_max = 0;  // reset
        }
        cur_res_max += nr;
        cur_res_min += nr;
    }

    ofstream fout("memory002.out");
    // No, 'max(res_min, res_max)' doesn't work
    fout << (ind_min < ind_max ? res_min : res_max);
}


// Note: This is some kind of LIS, lol.


// ID: #1446.