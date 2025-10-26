#include <fstream>
#include <vector>
#include <algorithm>
using namespace std;
const short MAX_NR = 2e2;
short tens_digit, ones_digit;
vector<short> raw_nrs;
vector<short> occ(MAX_NR + 1);
short n;


bool is_prime(const short &nr)
{
    if (nr == 2 || nr == 3)
    {
        return true;
    }
    if (nr % 2 == 0 || nr % 3 == 0 || nr < 2)
    {
        return false;
    }
    for (short cand_fac = 5; cand_fac * cand_fac <= nr; cand_fac += 6)
    {
        if (nr % cand_fac == 0 || nr % (cand_fac + 2) == 0)
        {
            return false;
        }
    }
    return true;
}


inline void go_to_next_digit(short &i)
{
    for (++i; i < n && raw_nrs[i] == raw_nrs[i - 1]; ++i);
}


int main()
{
    ifstream fin("control2.in");

    fin >> n;

    for (short i = 0; i < n; ++i)
    {
        short nr;
        fin >> nr;

        raw_nrs.emplace_back(nr);
        ++occ[nr];
    }

    sort(begin(raw_nrs), end(raw_nrs));

    // -1 if all current occurrences of numbers are odd;
    // 0 if all current occurrences of numbers are even;
    // 1 otherwise.
    // Initial value: -2 (so it doesn't interfere with the other values when checking).
    short cur_parity = -2;
    // So that we know when we've hit a 3-digit-grouping of the occurrences.
    short cur_cnt = 0;
    for (short i = 0; i < n;)
    {
        if (occ[raw_nrs[i]] % 2 == 0)
        {
            if (cur_parity == -1)
            {
                cur_parity = 1;
                while (i < n && ++cur_cnt != 3)
                {
                    go_to_next_digit(i);
                }
                go_to_next_digit(i);
            }
            else
            {
                cur_parity = 0;
                ++cur_cnt;
                go_to_next_digit(i);
            }
        }
        else
        {
            if (cur_parity == 0)
            {
                cur_parity = 1;
                while (i < n && ++cur_cnt != 3)
                {
                    go_to_next_digit(i);
                }
                go_to_next_digit(i);
            }
            else
            {
                cur_parity = -1;
                ++cur_cnt;
                go_to_next_digit(i);
            }
        }

        if (cur_cnt == 3)
        {
            if (cur_parity == 1)
            {
                ++ones_digit;
            }
            else
            {
                ++tens_digit;
            }
            cur_cnt = 0;
            cur_parity = -2;
        }
    }

    ofstream fout("control2.out");

    fout << 10 * tens_digit + ones_digit << "\n";
    fout << is_prime(10 * tens_digit + ones_digit);
}


// ID: #1443.