#include <fstream>
#include <bitset>
/* 0 <= N <= pow(2, 63) - 1;
 * 1 <= Q <= 63.
 */
unsigned long long N, Q, nr;
// internal_rep -> internal_representation
std::bitset<64> internal_rep;


int main()
{
    std::ifstream fisierIN("bits.in");
    fisierIN >> N >> Q;
    internal_rep = std::bitset<64>(N);
    std::ofstream fisierOUT("bits.out");
    for (unsigned i = 0; i < Q; ++i)
    {
        fisierIN >> nr;
        fisierOUT << internal_rep[nr];
    }
    fisierIN.close();
    fisierOUT.close();
    return 0;
}


// ID: #2560.
