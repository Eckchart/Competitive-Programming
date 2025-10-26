#include <fstream>
#include <iostream>
#include <algorithm>
using US = unsigned short;
char first_seq[1002], sec_seq[1002], LCS[1002];
US dp[1001][1001];


void print_LCS()
{
    US i, j;
    for (i = 1; first_seq[i]; ++i)
    {
        for (j = 1; sec_seq[j]; ++j)
        {
            if (first_seq[i] == sec_seq[j])
            {
                dp[i][j] = dp[i - 1][j - 1] + 1;
            }
            else
            {
                dp[i][j] = std::max(dp[i - 1][j], dp[i][j - 1]);
            }
        }
    }

    // "Build" the actual LCS itself:
    US q = i - 1, p = j - 1, max_len = dp[i - 1][j - 1];
    for (; max_len;)
    {
        if (first_seq[q] == sec_seq[p])
        {
            LCS[max_len--] = first_seq[q];  // Or 'sec_seq[q]'.
            --q, --p;
        }
        else if (dp[q - 1][p] == max_len)
        {
            --q;
        }
        else
        {
            --p;
        }
    }

    std::ofstream fisierOUT("subsircomunmaximal.out");
    for (US q = 1; LCS[q]; ++q)
    {
        fisierOUT << LCS[q];
    }
}


int main()
{
    std::ios_base::sync_with_stdio(0);
    std::ifstream fisierIN("subsircomunmaximal.in");
    fisierIN.tie(0);
    
    fisierIN >> (first_seq + 1) >> (sec_seq + 1);
    print_LCS();
}


// ID: #2529.
