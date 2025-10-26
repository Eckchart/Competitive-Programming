#include <fstream>
#include <string>
#include <cstring>
#include <vector>
using namespace std;
short cur_total_mod[16];
int nr_mults_Ionel, nr_mults_Georgel, nr_no_mults;
vector<short> nrs;
string cur_str_nr;
// For precalculating the result/modulus of 10^x % m,
// for every 0 <= x <= 99, and for every 2 <= m <= 15.
short pow10_mod[100][16];


inline void init_nrs()
{
    for (short nr = 2; nr <= 15; ++nr)
    {
        nrs.emplace_back(nr);
    }
}


// Only for computing 10^x % m (for 2 <= m <= 15) for x as
// big as 99 (and as low as 1).
short mod_exp(short a, short b, const short &mod)
{
    short res = 1;
    while (b)
    {
        if (b % 2)
        {
            res = (res * a) % mod;
        }
        a = (a * a) % mod;
        b /= 2;
    }
    return res;
}


inline void precalc_mods()
{
    for (short exp = 0; exp <= 99; ++exp)
    {
        for (const short &nr : nrs)
        {
            pow10_mod[exp][nr] = mod_exp(10, exp, nr);
        }
    }
}


void solve_cur_nr(const short &nr_digits)
{
    for (const short &nr : nrs)
    {
        for (short i = 0; i < nr_digits; ++i)
        {
            cur_total_mod[nr] = (cur_total_mod[nr] + pow10_mod[nr_digits - i - 1][nr] * (cur_str_nr[i] - '0')) % nr;
        }
    }

    // Will be 'false' after the 'for' block, if the current number is a multiple
    // of *ANY* number between 2 and 15, or, equivalently, if it has *ANY* divisors
    // in the range [2, 15]. 
    // Assume at first the current number has no divisors in the range [2, 15].
    bool has_no_divs = true;
    for (const short &nr : nrs)
    {
        if (cur_total_mod[nr] == 0)
        {
            has_no_divs = false;
            if (nr <= 9)
            {
                ++nr_mults_Ionel;
            }
            else
            {
                ++nr_mults_Georgel;
            }
        }
    }
    nr_no_mults += has_no_divs;
}


int main()
{
    init_nrs();
    precalc_mods();

    ifstream fin("cod1.in");

    short P;
    int N;
    fin >> P >> N;

    char cur_digit;
    short cur_nr_digits = 0;
    while (N--)
    {
        // Get current number.
        // First condition is so that we stop after reading the last number
        // (since there isn't a '#' after it).
        while (fin >> cur_digit && cur_digit != '#')
        {
            ++cur_nr_digits;
            cur_str_nr += cur_digit;
        }

        // Solve for current number (as dictated in the problem).
        solve_cur_nr(cur_nr_digits);

        // Reset.
        memset(cur_total_mod, 0, sizeof cur_total_mod);
        cur_str_nr = "";
        cur_nr_digits = 0;
    }

    ofstream fout("cod1.out");

    switch (P)
    {
    case 1:
        fout << nr_no_mults;
        break;
    case 2:
        fout << nr_mults_Ionel;
        break;

    default:
        fout << nr_mults_Georgel;
    }
}


// ID: #1697.