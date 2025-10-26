#include <iostream>
typedef unsigned short US;
typedef unsigned long UL;
/* 1 <= n, m <= 4;
 * 1 <= q, k <= n * m.
 */
US n, m;
US k, q;
US x, y;
UL nr_free_pos = 0;
bool A[5][5];


UL factorial(UL q)
{
    UL res = 1;
    for (UL i = 2; i <= q; ++i)
    {
        res *= i;
    }
    return res;
}


void mark(US a, US b)
{
    // mark line a
    for (US j = 1; j <= m; ++j)
    {
        A[a][j] = 1;
    }
    // mark column b
    for (US i = 1; i <= n; ++i)
    {
        A[i][b] = 1;
    }
}


int main()
{
    std::cin >> n >> m >> k >> q;
    for (US i = 0; i < k; ++i)
    {
        std::cin >> x >> y;
        mark(x, y);
    }
    for (US i = 1; i <= n; ++i)
    {
        for (US j = 1; j <= m; ++j)
        {
            if (A[i][j] == 0)
            {
                ++nr_free_pos;
            }
        }
    }
    if (q <= nr_free_pos)
    {
        std::cout << factorial(nr_free_pos) / factorial(nr_free_pos - q);
    }
    else
    {
        std::cout << 0;
    }
}


// The answer is A(nr_free_pos, q), A() representing arrangements,
// so I guess the name kind of gives it away...

// The reason I kept getting 80 points was because the mark()
// function was (initially) wrong (i.e. wrongly thought etc.).


// ID: #3321.