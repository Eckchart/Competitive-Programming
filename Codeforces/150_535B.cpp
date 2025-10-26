#include <iostream>
#include <cmath>
using namespace std;


int get_next(int nr)
{
    bool enc_4 = false;
    int new_nr = 0, cur_pow = 1;

    while (nr)
    {
        if (nr % 10 == 4)
        {
            if (!enc_4)
            {
                new_nr += 7 * cur_pow;
                enc_4 = true;
            }
            else
            {
                new_nr += 4 * cur_pow;
            }
        }
        else
        {
            if (!enc_4)
            {
                new_nr += 4 * cur_pow;
            }
            else
            {
                new_nr += 7 * cur_pow;
            }
        }

        cur_pow *= 10;
        nr /= 10;
    }

    return new_nr;
}


int main()
{
    cin.sync_with_stdio(0);

    int n;
    cin >> n;

    int nr_digits = log10(n) + 1;
    // I think this can be proved by induction (pretty easily, it seems!).
    int res_index = (1 << nr_digits) - 1;
    int cur_pow = 1, nr = 0;
    for (int i = 0; i < nr_digits; ++i)
    {
        nr += cur_pow * 4;
        cur_pow *= 10;
    }

    while (nr != n)
    {
        ++res_index;
        nr = get_next(nr);
    }

    cout << res_index;
}