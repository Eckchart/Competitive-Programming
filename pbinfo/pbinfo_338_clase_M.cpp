#include <fstream>
#include <ios>
#include <algorithm>
using US = unsigned short;
using ULL = unsigned long long;
US n, m, res_nr;
ULL a[10001], b[10001];


void binary_search()
{
    for (US i = 1; i <= n; ++i)
    {
        US left = 1, right = m, mid;
        while (left <= right)
        {
            // equivalent to (left + right) / 2, but runs
            // no risk of integer overflowing.
            mid = left + (right - left) / 2;
            if (a[i] == b[mid])
            {
                ++res_nr;
                break;
            }
            else if (b[mid] < a[i])
            {
                left = mid + 1;
            }
            else
            {
                right = mid - 1;
            }
        }
    }
}


int main()
{
    std::ios_base::sync_with_stdio(false);
    std::ifstream fisierIN("clase.in");
    fisierIN.tie(NULL);

    fisierIN >> n;
    for (US i = 1; i <= n; ++i)
    {
        fisierIN >> a[i];
    }
    fisierIN >> m;
    for (US j = 1; j <= m; ++j)
    {
        fisierIN >> b[j];
    }

    std::sort(a + 1, a + n + 1);
    std::sort(b + 1, b + m + 1);

    binary_search();

    std::ofstream fisierOUT("clase.out");
    fisierOUT.tie(NULL);
    fisierOUT << res_nr;
}


// ID: #2644.