#include <fstream>
constexpr long MAX_VALUE = 250001, DEF_VALUE = 1;
/* 1 <= n, m <= 250.000;
 * 1 <= k <= min(100.000, m);
 * 0 <= d[i] < l[i] < n (see the problem's page for
 * extra info on this)
 */
// Note: 'd[i]' is basically 'start', and 'l[i]' is basically 'end'.
// Note2: 'S' -> output variable.
long n, k, m, start, end, S = 0;
// index of this begins at 0, btw.
long A[MAX_VALUE];


// First part of '''Smenul lui Mars'''.
void mars(long a, long b, long Q[])
{
    Q[a] += DEF_VALUE;
    // not putting 'b + 1', and putting instead 'b' means that the 'b'
    // position itself is *not* to be increased by our value
    // (which is 'DEF_VALUE' in this particular case).
    Q[b] -= DEF_VALUE;
}


// Second part of '''Smenul lui Mars''',
// tailored specifically for this problem.
void mars2(long Q[], long &p)
{
    if (Q[0] < k)
    {
        ++p;
    }
    for (long i = 1; i < n; ++i)
    {
        Q[i] += Q[i - 1];
        if (Q[i] < k)
        {
            ++p;
        }
    }
}


int main()
{
    std::ifstream fisierIN("paint.in");
    fisierIN >> n >> k >> m;
    for (long i = 0; i < m; ++i)
    {
        fisierIN >> start >> end;
        end += start;  // not hard to see why...
        mars(start, end, A);
    }
    fisierIN.close();
    mars2(A, S);
    std::ofstream fisierOUT("paint.out");
    fisierOUT << S;
    fisierOUT.close();
    return 0;
}


// ID: #1233.