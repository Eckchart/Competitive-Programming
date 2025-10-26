#include <fstream>
constexpr auto MAX_SIZE = 100000;
/* 1 <= n, m <= 100.000;
 * 1 <= element of either sequence <= 1.000.000.
 */
long n, m, A[MAX_SIZE], B[MAX_SIZE], C[2 * MAX_SIZE];

int main()
{
    std::ifstream fisierIN("interclasare2.in");
    fisierIN >> n;
    for (long i = 0; i < n; ++i)
    {
        fisierIN >> A[i];
    }
    fisierIN >> m;
    for (long j = 0; j < m; ++j)
    {
        fisierIN >> B[j];
    }
    fisierIN.close();
    long i = 0, j = 0, k = 0;
    for (;i < n && j < m;)
    {
        if (A[i] < B[j])
        {
            ++i;
        }
        else if (B[j] < A[i])
        {
            ++j;
        }
        else
        {
            C[k++] = A[i++];
            ++j;
        }
    }
    // no need to do anything with remaining values in either
    // sequence, since it's not hard to see that if there are
    // any remaining values in either sequence, they are just
    // in ONE sequence, and so there is no way the other sequence
    // would have those values.
    std::ofstream fisierOUT("interclasare2.out");
    for (long q = 0; q < k; ++q)
    {
        fisierOUT << C[q] << " ";
        // Only 10 values per line (is) allowed.
        if (q % 10 == 9)
        {
            fisierOUT << "\n";
        }
    }
    fisierOUT.close();
    return 0;
}


// ID: #251.