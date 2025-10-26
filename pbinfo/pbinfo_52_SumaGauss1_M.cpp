#include <fstream>
using namespace std;
typedef unsigned big_nr[10000];
unsigned long long n, first, sec, third, fourth;  // 1 <= n <= 5 * pow(10, 8)
// 'num' -> numerator
big_nr num;


void multiply(big_nr x, unsigned long long y)
{
    unsigned long long t = 0;
    for (unsigned long long i = 1; i <= x[0]; ++i, t /= 10)
    {
        t += x[i] * y;
        x[i] = t % 10;
    }
    while (t != 0)
    {
        x[++x[0]] = t % 10;
        t /= 10;
    }
}


void pre_divide()
{
    first = n, sec = n + 1, third = n + 2;
    fourth = 3 * n * (n + 2) + 1;
    // two.
    // See the prime factorisation of 60 (to understand this).
    // We are basically dividing out these numbers such that
    // their final product will have been as if divided by 60
    // (hence the prime factorisation of 60).
    if (first % 2 == 0)
    {
        first /= 2;
        // if 'first' is divisible by 2, then so is 'third'.
        third /= 2;
    }
    else
    {
        sec /= 2;
        // if 'sec' is divisible by 2, then so is 'fourth'.
        fourth /= 2;
    }
    // three (not hard to see 3 can never divide 'fourth').
    if (first % 3 == 0)
    {
        first /= 3;
    }
    else if (sec % 3 == 0)
    {
        sec /= 3;
    }
    else
    {
        third /= 3;
    }
    // five (any of the numbers can divide 5).
    if (first % 5 == 0)
    {
        first /= 5;
    }
    else if (sec % 5 == 0)
    {
        sec /= 5;
    }
    else if (third % 5 == 0)
    {
        third /= 5;
    }
    else
    {
        fourth /= 5;
    }
}


int main()
{
    ifstream fisierIN("sumagauss1.in");
    fisierIN >> n;
    fisierIN.close();
    pre_divide();
    // Initialise.
    num[0] = num[1] = 1;
    // Do the calculations.
    multiply(num, first), multiply(num, sec);
    multiply(num, third), multiply(num, fourth);
    ofstream fisierOUT("sumagauss1.out");
    // Write the number to the folder.
    for (unsigned long i = num[0]; i >= 1; --i)
    {
        fisierOUT << num[i];
    }
    fisierOUT.close();
    return 0;
}


// ID: #2015.