#include <fstream>
#include <cstring>  // strlen()
#include <ios>
#include <algorithm>  // std::max(), std::reverse()
using US = unsigned short;
char first_seq[202], sec_seq[202];
US dp[201][201];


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

    // "Build" the LCS, digit by digit, the first digit we get actually
    // being the last digit of the resulting string we need, the second
    // being the second-to-last etc., which means we need to adjust stuff
    // a little to make it be in the right order; the difference between
    // the classic problem and this one is that we need to return
    // the common substring with the highest value, since we are
    // basically given numbers.

    US cur_len = dp[i - 1][j - 1], cur_max_digit = '0';
    US cur_i, cur_j, res_i = i - 1, res_j = j - 1;
    char LCS[202];
    // Signifies where the array stops (since we're outputting the
    // char as "LCS + 1", instead of doing it with a 'for'), otherwise
    // weird stuff happens; remove this line and see what happens :D
    // WE *DO* IN FACT need to make its size *at least* 202, since the
    // *VERY LAST* index cannot actually hold the null-terminator (i.e.
    // the index 202, in this case; the null-terminator would "sit" on
    // 201th index/position); see e.g.
    // https://www.pbinfo.ro/articole/19/siruri-de-caractere-in-c and
    // https://www.reddit.com/r/cpp_questions/comments/gz6t9g.
    LCS[cur_len + 1] = '\0';
    
    for (; cur_len >= 1; --cur_len, cur_max_digit = '0')
    {
        for (US i2 = res_i; i2 >= 1; --i2)
        {
            for (US j2 = res_j; j2 >= 1; --j2)
            {
                if (first_seq[i2] == sec_seq[j2] &&
                    first_seq[i2] > cur_max_digit &&
                    dp[i2][j2] == cur_len)
                {
                    cur_max_digit = first_seq[i2];  // or sec_seq[j2].
                    cur_i = i2 - 1;
                    cur_j = j2 - 1;
                }
            }
        }
        
        LCS[cur_len] = cur_max_digit;
        res_i = cur_i;
        res_j = cur_j;
    } 

    std::ofstream fisierOUT("codul.out");
    fisierOUT << (LCS + 1);
}


int main()
{
    std::ios_base::sync_with_stdio(0);
    std::ifstream fisierIN("codul.in");
    fisierIN.tie(0);
    
    fisierIN >> (first_seq + 1) >> (sec_seq + 1);
    // 400 iq
    std::reverse(first_seq + 1, first_seq + strlen(first_seq + 1) + 1);
    std::reverse(sec_seq + 1, sec_seq + strlen(sec_seq + 1) + 1);
    print_LCS();
}


// ID: #2139.
