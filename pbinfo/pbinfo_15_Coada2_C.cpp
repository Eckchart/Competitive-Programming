#include <iostream>
#include <fstream>
using namespace std;
long long int x, y, z;  // 0 <= x, y, z <= pow(10, 18)

int main()
{
    ifstream fisierIN("coada2.in");
    fisierIN >> x >> y >> z;
    fisierIN.close();
    long long int lc = y + z - x;  // lc = lungimea cozii.
    if (x >= y || x >= z) lc = -1;
    ofstream fisierOUT("coada2.out");
    fisierOUT << lc;
    fisierOUT.close();
    return 0;
}


// ID: #2337.
