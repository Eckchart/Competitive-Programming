#include <fstream>
/* 1 <= m <= 100;
 * 1 <= n <= 700.000;
 * 1 <= m * n <= 700.000;
 * 1 <= p <= 998.560.000;
 * 1 <= nr <= p.
 */
long m, n, p, nr, sm, cnt = 1, rsm = 0, max = 1, rmax = 1;
long v[700000];

int main()
{
    std::ifstream fisierIN("livada.in");
    fisierIN >> m >> n >> p;
    for (long i = 0; i < m; ++i)
    {
        for (long j = 0; j < n; ++j)
        {
            fisierIN >> v[j];
            if (!sm)
            {
                sm = v[j];
            }
            else
            {
                if (sm != v[j])
                {
                    --cnt;
                    if (!cnt)
                    {
                        sm = v[j];
                        cnt = 1;
                    }
                }
                else
                {
                    ++cnt;
                }
            }
        }
        if (cnt)
        {
            for (long j = 0, counter = 0; j < n; ++j)
            {
                if (v[j] == sm)
                {
                    ++counter;
                    if (counter == (n / 2) + 1)
                    {
                        ++rsm;
                        break;
                    }
                }
            }
        }

        // second requirement
        for (long j = 0, k = 1; k < n;)
        {
            if (v[k] == v[j])
            {
                ++max, ++k;
            }
            else
            {
                if (max > rmax)
                {
                    rmax = max;
                }
                max = 1;
                j = k, ++k;
            }
            if (k == n && max > rmax)
            {
                rmax = max;
            }
        }
        cnt = 1, max = 1;  // Resetting.
    }
    fisierIN.close();
    std::ofstream fisierOUT("livada.out");

    fisierOUT << rsm << "\n" << rmax;
    fisierOUT.close();
    return 0;
}


// ID: #1080.