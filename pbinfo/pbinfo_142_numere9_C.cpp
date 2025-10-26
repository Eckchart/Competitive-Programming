#include <fstream>
/* 0 < n <= 500;
 * 1 <= nr <= 60.000.
 */
unsigned n, nr, min_nr, max_nr, all_nrs[500 * 500 + 1];

int main()
{
    std::ifstream fisierIN("numere9.in");
    fisierIN >> n;
    for (unsigned i = 1; i <= n * n; ++i)
    {
        fisierIN >> nr;
        // index begins at 1.
        // note: if 'nr' weren't 0, you could have also just replaced
        // the value of 'all_nrs[nr]' with 1, and it would basically
        // be the same, since we only care about the values that are 0.
        all_nrs[nr] = nr;
    }
    fisierIN.close();
    std::ofstream fisierOUT("numere9.out");
    for (unsigned i = 1; i <= n * n; ++i)
    {
        if (all_nrs[i] == 0)
        {
            fisierOUT << i << " ";
            // We have found our lowest number, so no need
            // to go further.
            break;
        }
    }
    for (unsigned i = n * n; i >= 1; --i)
    {
        if (all_nrs[i] == 0)
        {
            fisierOUT << i;
            // We have found our highest number, so no need
            // to go further.
            break;
        }
    }
    fisierOUT.close();
    return 0;
}


// ID: #1374.