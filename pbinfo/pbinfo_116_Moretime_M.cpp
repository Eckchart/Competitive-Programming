#include <fstream>
// 'cp' and 'p' are solely output variables.
unsigned n, cp = 0, p = 0, j_1, q;  // 1 <= p <= cp <= n <= 10.000
unsigned long acc_nr, safety_fund, acc_nrs[10000],
              safety_funds[10000], resulting_acc_nrs[10000];
unsigned long long cur_sum;
bool found = false;


bool is_premium_client(unsigned long n)
{
    unsigned first_digit = n % 10, last_digit;
    while (n != 0)
    {
        if (n < 10)
        {
            last_digit = n % 10;
        }
        n /= 10;
    }
    return first_digit == last_digit;
}


int main()
{
    std::ifstream fisierIN("moretime.in");
    fisierIN >> n;
    for (unsigned i = 0, j = 0; i < n; ++i)
    {
        fisierIN >> acc_nr >> safety_fund;
        if (is_premium_client(acc_nr))
        {
            acc_nrs[j] = acc_nr;
            safety_funds[j++] = safety_fund;
            ++cp;
        }
    }
    fisierIN.close();
    std::ofstream fisierOUT("moretime.out");
    fisierOUT << cp << "\n";

    if (safety_funds[0] % cp == 0)
    {
        fisierOUT << 1 << "\n" << acc_nrs[0];
    }    
    else
    {
        for (unsigned i = 0; i <= cp - 1 && !found; ++i)
        {
            cur_sum = safety_funds[i];  // First element + reset.
            for (unsigned j = i == cp - 1 ? i : i + 1; j < cp; ++j)
            {
                if (cur_sum % cp == 0 || (cur_sum + safety_funds[j]) % cp == 0)
                {
                    resulting_acc_nrs[0] = acc_nrs[i];
                    found = true;
                    j_1 = i + 1, q = 1;
                    while (j_1 <= j)
                    {
                        resulting_acc_nrs[q++] = acc_nrs[j_1++];
                    }
                    break;
                }
                if (i != cp - 1)
                {
                    cur_sum += safety_funds[j];
                }
            }
        }

        fisierOUT << q << "\n";
        for (unsigned i = 0; i < q; ++i)
        {
            fisierOUT << resulting_acc_nrs[i] << " ";
        }
    }
    fisierOUT.close();
    return 0;
}


// ID: #2105.