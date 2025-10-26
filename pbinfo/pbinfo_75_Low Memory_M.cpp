#include <fstream>
unsigned short n;  // 1 <= n <= 3.000
// 'p' - the CURRENT element of the vector,
// which will be added to the 'V' vector.  
unsigned long long p, V[3000];

int main()
{
    std::ifstream fisierIN("low_memory.in");
    fisierIN >> n;
    for (unsigned i = 0; i < n; ++i)
    {
        fisierIN >> p;
        V[i] = p;
    }
    fisierIN.close();
    std::ofstream fisierOUT("low_memory.out");

    // The array is ALREADY sorted in an ascending order,
    // so we just need to display its elements
    // beginning from the last index of the array.
    // Since 'i' will always also be -1, we need to make it 'signed'.
    for (signed i = n - 1; i >= 0; --i)
    {
        fisierOUT << V[i] << " ";
    }
    fisierOUT.close();
    return 0;
}


// ID: #2459.