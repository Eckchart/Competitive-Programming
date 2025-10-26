#include <fstream>
#include <ios>
using US = unsigned short;
using big_nr = US[3000];
big_nr num, denom, new_denom;


void divide(big_nr x, US n)
{
    US r = 0;
    for (US i = x[0]; i >= 1; --i)
    {
        r = 10 * r + x[i];
        x[i] = r / n;
        r %= n;
    }
    for (; x[x[0]] == 0 && x[0] > 1; --x[0]);
}


// way faster like this than if we were to still do it with 'denom[]',
// cuz no 'memset' I reckon,,.
inline void build_new_denom(US &nr_nonzero_digits)
{
    new_denom[0] = nr_nonzero_digits + 1;
    new_denom[new_denom[0]] = 1;
}


void build_new_num(big_nr &new_num)
{
    US i;
    // get rid of leading/padding (before) zeroes of num[].
    for (i = num[0]; i >= 1 && num[i] == 0; --i, --new_num[0]);

    US new_num_ind;
    bool ok = true;
    if (i != 0)
    {
        new_num_ind = new_num[0];
        // get 'num[]' digits:
        for (; i >= 1;)
        {
            new_num[new_num_ind--] = num[i--];
        }
        ok = false;
    }

    // if the numerator is just 0 (that's what i = 0 means, but we
    // did it with a bool for that, since by this point, 'i' is always 0,
    // and thus checking i == 0 doesn't work, since it'd always return true),
    // then *also* get rid of leading/padding (*before*) zeroes of denom[].
    US j = denom[0];
    if (ok)
    {
        for (; j >= 1 && denom[j] == 0; --j, --new_num[0]);
        new_num_ind = new_num[0];
    }

    // get 'denom[]' digits:
    for (; new_num_ind >= 1;)
    {
        new_num[new_num_ind--] = denom[j--];
    }
}


int main()
{
    std::ios::sync_with_stdio(0);
    std::ifstream fisierIN("numar3.in");
    fisierIN.tie(0);

    fisierIN >> num[0] >> denom[0];

    for (US i = num[0]; i >= 1; --i)
    {
        fisierIN >> num[i];
    }

    US nr_zero_since_nonzero_digit = 0, denom_digits = 0;
    for (US i = denom[0], digit; i >= 1; --i)
    {
        fisierIN >> digit;
        ++denom_digits;
        denom[i] = digit;
        if (digit == 0)
        {
            ++nr_zero_since_nonzero_digit;
        }
        else
        {
            nr_zero_since_nonzero_digit = 0;
        }
    }
    denom_digits -= nr_zero_since_nonzero_digit;

    big_nr new_num;
    new_num[0] = num[0] + denom_digits;
    build_new_num(new_num);
    build_new_denom(denom_digits);

    while (new_num[1] % 2 == 0 && new_denom[1] % 2 == 0)
    {
        divide(new_num, 2);
        divide(new_denom, 2);
    }
    while (new_num[1] % 5 == 0 && new_denom[1] % 5 == 0)
    {
        divide(new_num, 5);
        divide(new_denom, 5);
    }

    std::ofstream fisierOUT("numar3.out");

OUTPUT:
    fisierOUT << new_num[0] << "\n";
    for (US i = new_num[0]; i >= 1; --i)
    {
        fisierOUT << new_num[i];
    }
    fisierOUT << "\n" << new_denom[0] << "\n";
    for (US i = new_denom[0]; i >= 1; --i)
    {
        fisierOUT << new_denom[i];
    }
}


// ID: #1081.