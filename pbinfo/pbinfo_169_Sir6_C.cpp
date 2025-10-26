#include <fstream>
/* N <= 100.000;
 * 1 <= element of the sequence <= 1.000.000;
 * P = 1 or P = 2.
 */
// 'cur_cnt' = 'cur_cunt'
long N, P, v[100000] = { 0 }, cur_cnt = 1, max_cnt = 1, nr_dup = 1;


int main()
{
    std::ifstream fisierIN("sir6.in");
    fisierIN >> P >> N;
    for (long i = 0; i < N; ++i)
    {
        fisierIN >> v[i];
    }
    fisierIN.close();

    if (P == 1)
    {
        for (long i = 1; i < N; ++i)
        {
            if (v[i - 1] == v[i])
            {
                ++cur_cnt;
            }
            else
            {
                if (cur_cnt > max_cnt)
                {
                    max_cnt = cur_cnt;
                }
                cur_cnt = 1;
            }
            if (i == N - 1 && cur_cnt > max_cnt)
            {
                max_cnt = cur_cnt;
            }
        }
        std::ofstream fisierOUT("sir6.out");
        fisierOUT << max_cnt;
        fisierOUT.close();
    }
    else
    {
        std::ofstream fisierOUT("sir6.out");
        for (long i = 1; i <= N; ++i)
        {
            if (v[i] == v[i - 1])
            {
                ++nr_dup;
            }
            else
            {
                fisierOUT << v[i - 1] << " " << nr_dup << " ";
                nr_dup = 1;
            }
        }
        fisierOUT.close();
    }
    return 0;
}


// ID: #1439.