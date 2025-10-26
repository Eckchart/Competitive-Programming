#include <fstream>
#include <cstring>  // memset()
typedef unsigned short US;
// the dimension of this needs to be at least 2883,
// since in the fast_exp function, we also multiply
// 'x' by itself, which can give very big results too,
// so it's not just 'storage' to take care of.
typedef US big_nr[3000];
US a, b, c;
big_nr aux_a, aux_b, aux_c;
big_nr pow, res;


struct Term
{
    big_nr first, second, third, fourth, fifth, sixth;
} term;


void Add(big_nr x, big_nr y)
{
    US t = 0;
    if (x[0] < y[0])
    {
        x[0] = y[0];
    }
    for (US i = 1; i <= x[0]; ++i, t /= 10)
    {
        t = x[i] + y[i] + t;
        x[i] = t % 10;
    }
    if (t == 1)
    {
        x[++x[0]] = t;
    }
}


US divide(big_nr x, US n = 2)
{
    US r = 0;
    for (US i = x[0]; i >= 1; --i)
    {
        r = 10 * r + x[i];
        x[i] = r / n;
        r %= n;
    }
    for (; x[x[0]] == 0 && x[0] > 1; --x[0]);
    return r;
}


void Multiply(big_nr x, big_nr y)
{
    US t = 0;
    big_nr z;
    for (US i = 1; i <= x[0] + y[0]; ++i)
    {
        z[i] = 0;
    }
    z[0] = x[0] + y[0] - 1;
    for (US i = 1; i <= x[0]; ++i)
    {
        for (US j = 1; j <= y[0]; ++j)
        {
            z[i + j - 1] += x[i] * y[j];
        }
    }
    for (US i = 1; i <= z[0]; ++i, t /= 10)
    {
        t += z[i];
        z[i] = t % 10;
    }
    if (t != 0)
    {
        z[++z[0]] = t;
    }
    for (US i = 0; i <= z[0]; ++i)
    {
        x[i] = z[i];
    }
}


void fast_exp(big_nr x, big_nr y, big_nr storage)
{
    while (y[1] != 0 || y[0] > 1)
    {
        // Note: y[1] is (actually) the last digit of the
        // number, since it's written in reverse and all.
        if (y[1] & 1)
        {
            Multiply(storage, x);
        }
        Multiply(x, x);
        divide(y);
    }
}


inline void init()
{
    aux_a[0] = aux_b[0] = aux_c[0] = pow[0] = pow[1] = 1;
    term.first[0] = term.second[0] = term.third[0] = 
    term.fourth[0] = term.fifth[0] = term.sixth[0] = 1;

    term.first[1] = term.second[1] = term.third[1] = 
    term.fourth[1] = term.fifth[1] = term.sixth[1] = 1;
}


void reset()
{
    memset(aux_a, 0, sizeof aux_a);
    memset(aux_b, 0, sizeof aux_b);
    memset(aux_c, 0, sizeof aux_c);
    memset(pow, 0, sizeof pow);
    aux_a[0] = aux_b[0] = aux_c[0] = pow[0] = pow[1] = 1;
    aux_a[1] = a, aux_b[1] = b, aux_c[1] = c;
}


int main()
{
    init();
    std::ifstream fisierIN("puteri5.in");
    fisierIN >> a >> b >> c;
    aux_a[1] = a, aux_b[1] = b, aux_c[1] = c;
    fast_exp(aux_b, aux_c, pow);  // b^c, store in pow
    fast_exp(aux_a, pow, term.first);  // a^pow, store in first term
    reset();
    fast_exp(aux_c, aux_b, pow);  // c^b, store in pow
    fast_exp(aux_a, pow, term.second);  // a^pow, store in second term 
    reset();
    fast_exp(aux_a, aux_c, pow);  // a^c, store in pow
    fast_exp(aux_b, pow, term.third);  // b^pow, store in third term
    reset();
    fast_exp(aux_c, aux_a, pow);  // c^a, store in pow
    fast_exp(aux_b, pow, term.fourth);  // b^pow, store in fourth term
    reset();
    fast_exp(aux_a, aux_b, pow);  // a^b, store in pow
    fast_exp(aux_c, pow, term.fifth);  // c^pow, store in fifth term
    reset();
    fast_exp(aux_b, aux_a, pow);  // b^a, store in pow
    fast_exp(aux_c, pow, term.sixth);  // c^pow, store in sixth term

    // Add up the terms into res.
    Add(res, term.first); Add(res, term.second); Add(res, term.third);
    Add(res, term.fourth); Add(res, term.fifth); Add(res, term.sixth);
    
    std::ofstream fisierOUT("puteri5.out");
    for (US i = res[0]; i >= 1; --i)
    {
        fisierOUT << res[i];
    }
}


// ID: #1503.
