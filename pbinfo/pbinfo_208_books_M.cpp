#include <iostream>  // this also includes <ios>
#include <unordered_map>
using L = long;
using UL = unsigned long;
/* 1 <= elems of 'a', elems of 'b' <= n <= 200.000;
 * elems of 'a' are all distinct among themselves;
 * elems of 'b' are all distinct among themselves.
 */
UL n;
UL last_index = 0;
std::unordered_map<UL, UL> index;


int main()
{
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);
    std::cout.tie(NULL);

    std::cin >> n;
    for (UL i = 0, nr; i < n; ++i)
    {
        std::cin >> nr;
        index[nr] = i;
    }
    for (UL i = 0, nr; i < n; ++i)
    {
        std::cin >> nr;
        if (index[nr] < last_index)
        {
            std::cout << "0 ";
            continue;
        }
        std::cout << index[nr] - (last_index - 1) << " ";
        last_index = index[nr] + 1;
    }
    
    return 0;
}


// ID: #2650.