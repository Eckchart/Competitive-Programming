#include <fstream>
typedef unsigned big_nr[150];
// 1 <= nr_digits of 'a', 'b' <= 100
big_nr a, b;


void Add(big_nr x, big_nr y)
{
    unsigned t = 0;
    if (x[0] < y[0])
    {
        x[0] = y[0];
    }
    for (unsigned i = 1; i <= x[0]; ++i, t /= 10)
    {
        t = x[i] + y[i] + t;
        x[i] = t % 10;
    }
    if (t == 1)
    {
        x[++x[0]] = t;
    }
}


int main()
{
    std::ifstream fisierIN("sumaxxl.in");
    fisierIN >> a[0];
    for (unsigned i = a[0]; i >= 1; --i)
    {
        fisierIN >> a[i];
    }
    fisierIN >> b[0];
    for (unsigned i = b[0]; i >= 1; --i)
    {
        fisierIN >> b[i];
    }
    fisierIN.close();

    Add(a, b);
    std::ofstream fisierOUT("sumaxxl.out");
    for (unsigned i = a[0]; i >= 1; --i)
    {
        fisierOUT << a[i];
    }
    fisierOUT.close();
    return 0;
}


// ID: #2393.