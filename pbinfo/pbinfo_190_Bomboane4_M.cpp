#include <fstream>
unsigned long long p, q;  // 1 <= p, q <= 10^18

int main()
{
    std::ifstream fisierIN("bomboane4.in");
    fisierIN >> p >> q;
    fisierIN.close();
    std::ofstream fisierOUT("bomboane4.out");
    for (long long x = 0;; ++x)
    {
        for (long long y = 0; y <= p; ++y)
        {
            if (p * (x + 1) == q * (y + 1))
            {
                // i.e. p * x + p - 1;
                // could have just as well done 'q * (y + 1) - 1'.
                fisierOUT << p * (x + 1) - 1;
                return 0;
            }
        }
    }
}


// ID: #2777