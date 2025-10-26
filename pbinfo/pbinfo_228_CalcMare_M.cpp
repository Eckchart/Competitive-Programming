#include <fstream>
#include <cstring>
/* 1 <= floor(log10(a)) + 1, floor(log10(b)) + 1 <= 1.000;
 * a >= b, for operation[0] = '-'.
 */
typedef unsigned short big_nr[1500];
char stringed_nr[1001];
char operation[1];
big_nr a, b;


// Convert/Assign the stringed given big number
// to a number of type 'big_nr'.
void convert(big_nr n)
{
    n[0] = strlen(stringed_nr);
    for (unsigned i = 1; i <= n[0]; ++i)
    {
        n[i] = stringed_nr[n[0] - i] - '0';
    }
}


void Add(big_nr x, big_nr y)
{
    unsigned short t = 0;
    if (x[0] < y[0])
    {
        x[0] = y[0];
    }
    for (unsigned short i = 1; i <= x[0]; ++i, t /= 10)
    {
        t = x[i] + y[i] + t;
        x[i] = t % 10;
    }
    if (t == 1)
    {
        x[++x[0]] = t;
    }
}


void Subtract(big_nr x, big_nr y)
{
    unsigned short j;
    for (unsigned short i = 1; i <= x[0]; ++i)
    {
        if (x[i] >= y[i])
        {
            x[i] -= y[i];
        }
        else
        {
            j = i + 1;
            while (x[j] == 0)
            {
                x[j++] = 9;
            }
            --x[j];
            x[i] = 10 + x[i] - y[i];
        }
    }
    for (; x[x[0]] == 0 && x[0] > 1; --x[0]);
}


int main()
{
    std::ifstream fisierIN("calcmare.in");
    fisierIN >> stringed_nr;
    convert(a);
    fisierIN >> stringed_nr;
    convert(b);
    fisierIN >> operation;
    fisierIN.close();

    // Note: `operation == "+"` doesn't really work.
    if (operation[0] == '+')
    {
        Add(a, b);
    }
    else  // operation[0] = '-'
    {
        Subtract(a, b);
    }

    std::ofstream fisierOUT("calcmare.out");
    for (unsigned short i = a[0]; i >= 1; --i)
    {
        fisierOUT << a[i];
    }
    fisierOUT.close();
    return 0;
}


// ID: #2266.