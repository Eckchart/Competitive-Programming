#include <iostream>
using namespace std;
const int UPPER_BOUND = 1e3;


int main()
{
    int res = 0;

    for (int nr = 1; nr < UPPER_BOUND; ++nr)
    {
        if (nr % 3 == 0 || nr % 5 == 0)
        {
            res += nr;
        }
    }

    cout << res;
}
