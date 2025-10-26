#include <fstream>
#include <vector>
#include <algorithm>
typedef unsigned long UL;
/* 1 <= n <= 100.000;
 * 1 <= k <= 25.000;
 * n % k = 0;
 * 0 <= abs(element of array) < 1.000.000.000.
 */
UL n, k;
double nr;
std::vector<double> v;


int main()
{ 
    std::ifstream fisierIN("r10.in");
    std::ofstream fisierOUT("r10.out");
    fisierIN >> n >> k;
    for (UL i = 0; i < n / k; ++i)
    {
        for (UL i = 0; i < k; ++i)
        {
            fisierIN >> nr;
            v.push_back(nr);
        }
        std::sort(v.begin(), v.end());
        for (double nr : v)
        {
            fisierOUT << nr << " ";
        }
        v.clear();
    }
}


// ID: #3174.
