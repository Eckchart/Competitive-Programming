#include <fstream>
/* 1 <= x, y <= 9;
 * 0 <= z <= 9.
 */
unsigned short x, y, z;

int main()
{
    std::ifstream fisierIN("xyz.in");
    fisierIN >> x >> y >> z;
    fisierIN.close();
    std::ofstream fisierOUT("xyz.out");
    fisierOUT << y;
    // 'x - 1' -> how many times the digit 'z' appears.
    for (unsigned short i = 0; i < x - 1; ++i)
    {
        fisierOUT << z;
    }
    fisierOUT.close();
    return 0;
}


// ID: #2096.