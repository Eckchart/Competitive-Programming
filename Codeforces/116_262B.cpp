#include <iostream>
#include <algorithm>
using namespace std;


int main()
{
    cin.sync_with_stdio(0);

    int n, k;
    cin >> n >> k;

    int res_sum = 0, min_nr = 1e4;
    for (int i = 0; i < n; ++i)
    {
        int nr;
        cin >> nr;

        if (k && nr < 0)
        {
            --k;
            nr = -nr;
            res_sum += nr;
        }
        else
        {
            res_sum += nr;
        }
        min_nr = min(min_nr, nr);
    }

    if (k % 2)
    {
        res_sum -= 2 * min_nr;
    }

    cout << res_sum;
}