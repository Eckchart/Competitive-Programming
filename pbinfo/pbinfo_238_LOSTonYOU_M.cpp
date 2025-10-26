#include <fstream>
unsigned short n, p;  // 1 <= n, p <= 1.000

int main()
{
    std::ifstream fisierIN("lostonyou.in");
    fisierIN >> n >> p;
    fisierIN.close();

    std::ofstream fisierOUT("lostonyou.out");
    fisierOUT.close();
    return 0;
}

// begin with n + 3 (not really...);
// see for each element how many there are whose product is lower than p
// or smthn like that.



// ID: #2028