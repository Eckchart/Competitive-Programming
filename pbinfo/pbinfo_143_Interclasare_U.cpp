#include <fstream>
constexpr auto MAX_SIZE = 100000;
/* 1 <= n, m <= 100.000;
 * 1 <= element of either sequence <= 1.000.000.
 */
long n, m, A[MAX_SIZE], B[MAX_SIZE], C[2 * MAX_SIZE];

int main()
{
    std::ifstream fisierIN("interclasare.in");
    fisierIN >> n;
    for (long i = 0; i < n; ++i)
    {
        fisierIN >> A[i];
    }
    fisierIN >> m;
    for (long i = 0; i < m; ++i)
    {
        fisierIN >> B[i];
    }
    fisierIN.close();
    long i = 0, j = 0, k = 0;
    for (;i < n && j < m;)
    {
        if (A[i] <= B[j])
        {
            C[k++] = A[i++];
        }
        else
        {
            C[k++] = B[j++];
        }
    }
    // not hard to see that either 'i' or 'j' will in fact be
    // 'n', respectively 'm' in the end, and not 'n - 1' and,
    // respectively, 'm - 1'.
    if (i == n)
    {
        while (j < m)
        {
            C[k++] = B[j++];
        }
    }
    else
    {
        while (i < n)
        {
            C[k++] = A[i++];
        }
    }
    std::ofstream fisierOUT("interclasare.out");
    // or 'q < k' ('<' and not '<=' because 'k' will always be
    // one more than the last index of 'C').
    for (long q = 0; q < n + m; ++q)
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


// ID: #241.