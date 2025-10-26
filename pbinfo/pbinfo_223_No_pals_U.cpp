#include <fstream>
const long modulo = 666013;
unsigned long n;  // 1 <= n <= 100.000
long cur_nr_of_total_nrs = 9, mult_10 = 9;


inline void modulo1(long &q)
{
    // Doesn't have much sense to modulo the 10 too.
    q = (q % modulo * 10) % modulo;
}


inline long modulo2()
{
    if (cur_nr_of_total_nrs % modulo - mult_10 % modulo >= 0)
    {
        return (cur_nr_of_total_nrs % modulo - mult_10 % modulo) % modulo;
    }
    else
    {
        return (cur_nr_of_total_nrs % modulo - mult_10 % modulo + modulo) % modulo;
    }
}


int main()
{
    std::ifstream fisierIN("no_pals.in");
    fisierIN >> n;
    fisierIN.close();

    std::ofstream fisierOUT("no_pals.out");
    for (unsigned long i = 1; i <= n; ++i)
    {
        fisierOUT << modulo2() << "\n";
        modulo1(cur_nr_of_total_nrs);
        if (i % 2 == 0)
        {
            modulo1(mult_10);
        }
    }
    fisierOUT.close();
    return 0;
}


// ID: #2882.