#include <fstream>
#include <cstring>  // strlen()
typedef unsigned big_nr[200];
big_nr n;  // 1 <= floor(log10(n)) + 1 <= 100
unsigned u, v;
char stringed_nr[100];


// Copies the contents of the big_nr type variable 'A' into 'B'.
void copy(big_nr A, big_nr B)
{
    for (unsigned i = 0; i <= A[0]; ++i)
    {
        B[i] = A[i];
    }
}


// Convert/Assign the stringed given big number (i.e. 'n')
// to a number of type 'big_nr'.
void convert()
{
    n[0] = strlen(stringed_nr);
    for (unsigned i = 1; i <= n[0]; ++i)
    {
        n[i] = stringed_nr[n[0] - i] - '0';
    }
}


void divide(big_nr x, unsigned n)
{
    int r = 0;
    for (unsigned i = x[0]; i >= 1; --i)
    {
        r = 10 * r + x[i];
        x[i] = r / n;
        r %= n;
    }
    for (; x[x[0]] == 0 && x[0] > 1; --x[0]);
}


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


void Subtract(big_nr x, big_nr y)
{
    int j, t = 0;
    for (unsigned i = 1; i <= x[0]; ++i)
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
    std::ifstream fisierIN("numere20.in");
    fisierIN >> stringed_nr >> u >> v;
    fisierIN.close();
    convert();
    big_nr A, B, C;

    copy(n, A);
    divide(A, u);  // A = n / u

    copy(n, B);
    divide(B, v);  // B = n / v

    Add(A, B);  // A = A + B = n / u + n / v
    // By this point, 'A' will be equal to:
    // 'n / u + n / v'.

    copy(n, C);
    divide(C, u * v);
    // By this point, 'C' will be equal to:
    // 'n / (u * v)' 

    Subtract(n, A);  // n = n - (n / u + n / v)

    Add(n, C);  // n = n + n / (u * v)

    std::ofstream fisierOUT("numere20.out");
    for (unsigned i = n[0]; i >= 1; --i)
    {
        fisierOUT << n[i];
    }
    fisierOUT.close();
    return 0;
}


// ID: #2229.