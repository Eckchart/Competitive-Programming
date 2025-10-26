#include <fstream>
unsigned long S, n, m;  // 1 <= S <= 2.000.000.000


void problem(unsigned long q = 2 * S)
{
    std::ofstream fisierOUT("sumagauss2.out");
    for (unsigned long factor = 1; factor * factor < q; ++factor)
    {
        if (q % factor == 0)
        {
            // Note: factor * factor is never equal to q, since
            // we put the condition that factor * factor < q.
            n = (factor + ((2 * S) / factor) - 1) / 2;
            m = n - factor;
            if (n - m == factor && n + m + 1 == q / factor)
            {
                fisierOUT << n << " " << m << "\n";
            }
        }
    }
    fisierOUT.close();
}


int main()
{
    std::ifstream fisierIN("sumagauss2.in");
    fisierIN >> S;
    fisierIN.close();
    problem();
    return 0;
}


// ID: #2021.