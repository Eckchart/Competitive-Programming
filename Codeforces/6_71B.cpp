#include <iostream>
#include <cmath>
#include <algorithm>  // std::fill()
typedef unsigned short US;
typedef long double LD;
/* 1 <= n, k <= 100;
 * 0 <= t <= 100.
 */
US n, k, t;
US a[101];


int main()
{
    std::cin >> n >> k >> t;
    US nr_compl_sqs = floor(((LD)t / 100) * n);
    std::fill(a, a + nr_compl_sqs, k);

    US sum_compl_sqs = nr_compl_sqs * k;
    US max_sum = k * n;
    LD percent = ((LD)sum_compl_sqs * 100) / max_sum;
    LD rem_percent = t - percent;

    a[nr_compl_sqs] = floor((rem_percent / 100) * max_sum);
    for (US i = 0; i < n; ++i)
    {
        std::cout << a[i] << " ";
    }
}
