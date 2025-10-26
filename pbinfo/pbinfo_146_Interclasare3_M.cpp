#include <fstream>
#include <iostream>
constexpr auto MAX_SIZE = 100000;
/* 1 <= n, m <= 100000;
 * 1 <= element of either sequence <= 999.999.999;
 */
long n, m, A[MAX_SIZE], B[MAX_SIZE], C[2 * MAX_SIZE];

int main()
{
    std::ifstream fisierIN("interclasare3.in");
    fisierIN >> n >> m;
    for (long i = 0; i < n; ++i)
    {
        fisierIN >> A[i];
    }
    for (long i = m - 1; i >= 0; --i)
    {
        fisierIN >> B[i];
    }
    fisierIN.close();
    long i = 0, j = 0, k = 0;
    for (;i < n && j < m;)
    {
        // This translates to "get 'i' to an index whose value
        // isn't odd".
        while (A[i] % 2 != 0)
        {
            ++i;
        }
        // This translates to "get 'j' to an index whose value
        // isn't odd".
        while (B[j] % 2 != 0)
        {
            ++j;
        }

        // We'll encounter no *odd* elements by this point.
        if (A[i] <= B[j])
        {
            C[k++] = A[i++];
        }
        else
        {
            C[k++] = B[j++];
        }
    }
    if (i == n)
    {
        while (j < m)
        {
            if (B[j] % 2 == 0)
            {
                C[k++] = B[j];
            }
            // We increment 'j' regardless of the truth value
            // of the condition above.
            ++j;
        }
    }
    else
    {
        while (i < n)
        {
            if (A[i] % 2 == 0)
            {
                C[k++] = A[i];
            }
            // We increment 'i' regardless of the truth value
            // of the condition above.
            ++i;
        }
    }
    std::ofstream fisierOUT("interclasare3.out");
    for (long q = 0; q < k; ++q)
    {
        fisierOUT << C[q] << " ";
        // Only *20* values per line (is) allowed.
        if (q % 20 == 19)
        {
            fisierOUT << "\n";
        }
    }
    fisierOUT.close();
    return 0;
}


// ID: #284.