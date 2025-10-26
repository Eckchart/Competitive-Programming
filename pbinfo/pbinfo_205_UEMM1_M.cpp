#include <iostream>
#include <cstring>  // for pbinfo (memset); <string.h> also works
#include <stack>
/* 1 <= n <= 100.000;
 * 1 <= element of the sequence (i.e. 'nr') < 1.000.000.
 */
unsigned long n, nr;
std::stack<unsigned long> nrs, indexes;
long v[100000];


int main()
{
    memset(v, -1, sizeof v);
    std::cin >> n;
    for (unsigned i = 0; i < n; ++i)
    {
        std::cin >> nr;
        if (!nrs.empty())
        {
            while (!nrs.empty() && nr > nrs.top())
            {
                v[indexes.top()] = nr;
                nrs.pop();
                indexes.pop();
            }
        }
        nrs.push(nr);
        indexes.push(i);
    }
    for (unsigned i = 0; i < n; ++i)
    {
        std::cout << v[i] << " ";
    }
    return 0;
}


// ID: #1884