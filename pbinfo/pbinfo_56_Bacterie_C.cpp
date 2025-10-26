#include <fstream>
using namespace std;
/* 1 <= n <= pow(10, 9);
 * 1 <= n <= pow(10, 9);
 * 'n' = number of rows;
 * 'm' = number of columns.
 */
unsigned long long int n, m;

int main()
{
    ifstream fisierIN("bacterie.in");
    fisierIN >> n >> m;
    fisierIN.close();
    ofstream fisierOUT("bacterie.out");
    // (Equals 'n' if 'n' <= 'm'; else, it equals 'm').
    unsigned long long int number_of_years_of_infection = (n <= m) ? n : m;
    // 1 + 2 + 3 + ... + number_of_years_of_infection.
    fisierOUT << n*m - (number_of_years_of_infection*(number_of_years_of_infection + 1))/2;
    fisierOUT.close();
    return 0;
}


// ID: #1943.
