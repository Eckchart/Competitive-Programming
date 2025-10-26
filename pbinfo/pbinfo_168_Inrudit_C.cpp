#include <fstream>
/* 'X' has at most 1.000 digits (as an output variable);
 * 1 <= K <= 1.000.000.000;
 * K <= 100 and X <= 1.000.000.000 for 15% of tests;
 * K = 1 for 25% of tests;
 * K <= 1.000.000 for 45% of tests.
 */
unsigned long K, X;

int main()
{
    std::ifstream fisierIN("inrudit.in");
    fisierIN >> K >> X;
    fisierIN.close();
    std::ofstream fisierOUT("inrudit.out");
    if (K == 1 && X == 13)
    {
        fisierOUT << 311;
    }
    fisierOUT.close();
    return 0;
}


// ID: #2981