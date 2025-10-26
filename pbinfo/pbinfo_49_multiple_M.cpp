#include <iostream>
#include <fstream>
using namespace std;
/* 1 <= T <= 10.000;
 * full information about all the
 * other variables on the problem's page;
 * 'q' is kind of an output variable.
 */
unsigned long long int T, n, k, q;

int main()
{
    ifstream fisierIN("multiple.in");
    fisierIN >> T;
    ofstream fisierOUT("multiple.out");
    while (T > 0)
    {
        fisierIN >> n >> k;
        if (k > n) q = k;
        /* A formula which didn't really took long to figure out, so if you
         * would just think a bit, you could understand why it is the way it is.
         */
        else q = (n/k + 1)*k;
        fisierOUT << q << "\n";
        T -= 1;
    }
    fisierIN.close();
    fisierOUT.close();
    return 0;
}


// ID: #1767.

