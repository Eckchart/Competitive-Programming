#include <fstream>
using namespace std;
/* 1 <= n <= 5 * pow(10, 9);
 * 1 <= M1, M2 <= 2.500.
 */
unsigned long long int n, M1, M2;

int main()
{
    unsigned long long int numarul_de_zile;
    ifstream fisierIN("rapunzel.in");
    fisierIN >> n >> M1 >> M2;
    fisierIN.close();
    numarul_de_zile = M1 + M2;
    if (n%numarul_de_zile == 0) numarul_de_zile = n/numarul_de_zile;
    else (numarul_de_zile = n/numarul_de_zile + 1);
    ofstream fisierOUT("rapunzel.out");
    fisierOUT << numarul_de_zile;
    fisierOUT.close();
    return 0;
}


// ID: #2311.
