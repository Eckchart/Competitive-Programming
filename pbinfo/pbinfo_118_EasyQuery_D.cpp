#include <fstream>
using LL = long long;
constexpr LL MAX_VALUE = 100001;
/* 1 <= N, T <= 10^5;
 * // not sure what 'v_i' is. 
 * 0 <= v_i, p <= 10^9.
 */
LL N, T, option, x, y, p;
LL A[MAX_VALUE], B[MAX_VALUE] = { 0 };


// 'V[]' - a vector.
// 'a' - starting point (inclusive);
// 'b' - end point (inclusive);
// 'q' - value (negative or positive (or 0 as well)).
void mars(LL a, LL b, LL q, LL V[MAX_VALUE])
{
    V[a] += option == 1 ? q : -q;
    V[b + 1] -= option == 1 ? q : -q;
}


// 'V[]' -> a vector of length 'N'.
void mars2(LL V[MAX_VALUE])
{
    for (long i = 2; i <= N; ++i)
    {
        V[i] += V[i - 1];
    }
}


int main()
{
    std::ifstream fisierIN("easyquery.in");
    fisierIN >> N;
    for (long i = 1; i <= N; ++i)
    {
        fisierIN >> A[i];
    }
    fisierIN >> T;
    for (long i = 1; i <= T; ++i)
    {
        fisierIN >> option >> x >> y >> p;
        mars(x, y, p, B);
    }
    fisierIN.close();

    mars2(B);

    for (long i = 1; i <= N; ++i)
    {
        A[i] += B[i];
    }
    std::ofstream fisierOUT("easyquery.out");
    // Note: if you did something like
    // 'for (long q : A)', then you would have got shown all the
    // 10^5 elements of it, regardless of their value, so yeah,
    // just saying so you know what to expect in the future.
    for (long i = 1; i <= N; ++i)
    {
        fisierOUT << A[i] << " ";
    }
    fisierOUT.close();
    return 0;
}


// ID: #1268.