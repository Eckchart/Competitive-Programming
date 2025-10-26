#include <fstream>
/* 0 <= D <= 100; 
 * 1 <= B <= A <= pow(10, 6);
 * 1 <= N <= pow(10, 9).
 */
unsigned short D;
unsigned long long A, B, N, H;  // 'H' - Output variable.

int main()
{
    std::ifstream fisierIN("planta.in");
    fisierIN >> D >> A >> B >> N;
    fisierIN.close();
    H = N%2 == 0 ? D + (N / 2) * (A - B) : D + (N / 2) * (A - B) + A;
    std::ofstream fisierOUT("planta.out");
    fisierOUT << H;
    fisierOUT.close();
    return 0;
}


// ID: #2908.