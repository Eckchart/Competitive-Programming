#include <fstream>
#include <cstring>
#include <algorithm>
typedef unsigned long UL;
unsigned short p;
char stack[100001], seq[100001];
UL L = 0;

int main()
{
    std::ifstream fisierIN("charlie.in");
    fisierIN >> p >> seq;
    // (very significant) performance improvement..
    UL len_seq = strlen(seq);

    if (p == 1)
    {
        for (UL i = 0, cur_len = 0; i < len_seq - 2; ++i, cur_len = 0)
        {
            while (seq[i] > seq[i + 1] && seq[i + 1] < seq[i + 2])
            {
                cur_len += 2;
                i += 2;
            }
            L = std::max(L, cur_len);
        }
        
        std::ofstream fisierOUT("charlie.out");
        fisierOUT << ++L;
    }
    else
    {
        stack[0] = seq[0];
        stack[1] = seq[1];
        UL top = 1, sum = 0;
        
        // Note: It basically doesn't matter the order in which you
        // eliminate them, it's always going to give you the "maximum"
        // sum, which is in fact thus the only possible sum; more info
        // on the problem's indications page.
        for (UL i = 2; i < len_seq; ++i)
        {
            while (seq[i] > stack[top] && stack[top] < stack[top - 1])
            {
                sum += std::max(stack[top - 1] - 'a' + 1, seq[i] - 'a' + 1);
                --top;
            }
            stack[++top] = seq[i];
        }

        std::ofstream fisierOUT("charlie.out");
        for (UL i = 0; i <= top; ++i)
        {
            fisierOUT << stack[i];
        }
        fisierOUT << "\n" << sum;
    }
}

// so the reason why it would give T.L.E. for 9 tests if we used
// type char[] for 'seq' is because of the strlen(seq), which, since
// we used a lot (relatively) in the program, would slow it down too much,
// so all we had to do was just store that value in another variable, and
// then all the tests would get 0 seconds time. To be honest, this is kind
// of surprising though, since I didn't really expect that using strlen(seq)
// only that many times (not a lot I thought) would slow down the program
// that much, so I guess as a rule of thumb you should asssign the length
// of a char (or some sequence) to a variable if you use its length in loops,
// |***although I do not know if by using the function (strlen()) in loops, you're
// calculating it every iteration*** <- to research| or if you use it (quite a lot)
// in other places.


// ID: #1133.