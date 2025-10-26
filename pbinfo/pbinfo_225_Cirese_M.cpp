#include <iostream>
unsigned n, m, k;  // 1 <= n, m, k <= 100
unsigned i1, i2, j1, j2;  // if 'j1' doesn't work, try ::j1 or smthn??,,
unsigned max = 0;
unsigned A[101][101];


unsigned area_quant(unsigned x1, unsigned x2, unsigned y1, unsigned y2)
{
    unsigned s = 0;
    for (unsigned i = x1; i <= y1; ++i)
    {
        for (unsigned j = x2; j <= y2; ++j)
        {
            s += A[i][j];
        }
    }
    return s;
}


int main()
{
    std::cin >> n >> m >> k;
    for (unsigned i = 1; i <= n; ++i)
    {
        for (unsigned j = 1; j <= m; ++j)
        {
            std::cin >> A[i][j];
        }
    }
    for (unsigned i = 0; i < k; ++i)
    {
        std::cin >> i1 >> i2 >> j1 >> j2;
        unsigned cur_area_sum = area_quant(i1, i2, j1, j2);
        if (!max || cur_area_sum > max)
        {
            max = cur_area_sum;
        }
    }
    std::cout << max;
    return 0;
}


// ID: #764.