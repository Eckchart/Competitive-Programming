#include <fstream>
#include <math.h>
#include <cstring>
typedef short S;
typedef unsigned short US;
typedef US big_nr[25];
big_nr N;  // 0 <= floor(log10(N)) <= 22
char str_nr[25];


void convert(char q[], big_nr storage)
{
    storage[0] = strlen(q);
    for (US i = storage[0]; i >= 1; --i)
    {
        storage[i] = str_nr[storage[0] - i] - '0';
    }
}


void add(big_nr x, US y)
{
    US t = 0;
    if (x[0] < floor(log10(y)) + 1)
    {
        x[0] = floor(log10(y)) + 1;
    }
    for (US i = 1; i <= x[0]; ++i, t /= 10, y /= 10)
    {
        t = x[i] + y % 10 + t;
        x[i] = t % 10;
    }
    if (t == 1)
    {
        x[++x[0]] = t;
    }
}


void subtract(big_nr x, US y)
{
    US j;
    for (US i = 1; i <= x[0] && y != 0; ++i)
    {
        if (x[i] >= y % 10)
        {
            x[i] -= (y % 10);
            y /= 10;
        }
        else
        {
            j = i + 1;
            while (x[j] == 0)
            {
                x[j++] = 9;
            }
            --x[j];
            x[i] = 10 + x[i] - (y % 10);
            y /= 10;
        }
    }
}


// we in fact only need the remainder of x when it's divided by 11,
// and not to divide x itself (which is why we always make a copy of x
// in the function).
US divide(big_nr x, US n = 11)
{
    big_nr aux_x;
    // aux_x = x
    // apparently it should be sizeof aux_x, and not sizeof (x) ?...
    // todo: research about . ..
    memcpy(aux_x, x, sizeof aux_x);
    US r = 0;
    for (US i = aux_x[0]; i >= 1; --i)
    {
        r = 10 * r + aux_x[i];
        aux_x[i] = r / n;
        r %= n;
    }
    for (; aux_x[aux_x[0]] == 0 && aux_x[0] > 1; --aux_x[0]);
    return r;
}


bool is_bal(big_nr q)
{
    US even = 0, odd = 0;
    // odd
    for (S i = q[0]; i >= 1; i -= 2)
    {
        odd += q[i];
    }
    // even
    for (S i = q[0] - 1; i >= 1; i -= 2)
    {
        even += q[i];
    }
    return even == odd;
}


int main()
{
    std::ifstream fisierIN("ech.in");
    fisierIN >> str_nr;
    convert(str_nr, N);

    // First, get N to the closest number, strictly
    // higher than it, divisible by 11:
    // N = N + 11
    add(N, 11);
    // N = N - (N % 11)
    subtract(N, divide(N));

    // N = N + 11, until we get it to be a balanced number.
    for (; !is_bal(N); add(N, 11));

    std::ofstream fisierOUT("ech.out");
    for (US i = N[0]; i >= 1; --i)
    {
        fisierOUT << N[i];
    }
}


// ID: #1141.