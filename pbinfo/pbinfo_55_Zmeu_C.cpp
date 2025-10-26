#include <fstream>
using namespace std;
/* 1 <= N <= pow(10, 11);
 * 1 <= M <= pow(10, 9).
 */
unsigned long long int N, M;

int main()
{
    ifstream fisierIN("zmeu.in");
    fisierIN >> N >> M;
    fisierIN.close();
    ofstream fisierOUT("zmeu.out");
    unsigned long long int q = N/(2*M);
    fisierOUT << q << "\n" << 2*M*(q + 1) - N;
    fisierOUT.close();
    return 0;
}


// ID: #2876.
