#include <fstream>
constexpr long long MAX_VALUE = 1000001;
/* 1 <= N <= 100.000;
 * -1.000.000.000 <= A[i], val <= 1.000.000.000;
 * 1 <= st <= dr <= N;
 * 1 <= poz <= N.
 */
long long N, st, dr, val, poz, nr_op1, nr_op2;
long long A[MAX_VALUE], B[MAX_VALUE] = { 0 };


void mars(long long a, long long b, long long q, long long V[MAX_VALUE])
{
    V[a] += q;
    V[b + 1] -= q;
}


void mars2(long long V[MAX_VALUE])
{
    for (long i = 2; i <= N; ++i)
    {
        V[i] += V[i - 1];
    }
}


int main()
{
    std::ifstream fisierIN("twoop.in");
    fisierIN >> N >> nr_op1 >> nr_op2;
    for (long i = 1; i <= N; ++i)
    {
        fisierIN >> A[i];
    }
    for (long i = 1; i <= nr_op1; ++i)
    {
        fisierIN >> st >> dr >> val;
        mars(st, dr, val, B);
    }

    mars2(B);
    std::ofstream fisierOUT("twoop.out");
    for (long i = 1; i <= nr_op2; ++i)
    {
        fisierIN >> poz;
        fisierOUT << A[poz] + B[poz] << "\n";
    }
    fisierIN.close();
    fisierOUT.close();
    return 0;
}


// ID: #1835.