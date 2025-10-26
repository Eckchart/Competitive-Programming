#include <fstream>
#include <unordered_map>
#include <algorithm>
typedef unsigned long UL;
typedef unsigned short in_both_seq;
typedef UL nr;
UL x, n, m;
UL a[100001], b[100001], sorted[100001], seq_nr;
UL len_a = 1, len_b = 1, len_sorted = 1;
std::unordered_map<nr, in_both_seq> first_seq;


int main()
{
    std::ifstream fisierIN("interclasm.in");
    fisierIN >> x >> n; 
    for (UL i = 1; i <= n; ++i)
    {
        fisierIN >> seq_nr;
        if (seq_nr % x == 0)
        {
            a[len_a++] = seq_nr;
            first_seq[seq_nr] = 1;
        }
    }

    fisierIN >> m;
    for (UL i = 1; i <= m; ++i)
    {
        fisierIN >> seq_nr;
        if (seq_nr % x == 0)
        {
            b[len_b++] = seq_nr;
            if (first_seq[seq_nr])
            {
                first_seq[seq_nr] = 2;
            }
        }
    }
    for (UL i = 1; i < len_a; ++i)
    {
        if (first_seq[a[i]] != 2)
        {
            sorted[len_sorted++] = a[i];
        }
    }
    for (UL j = 1; j < len_b; ++j)
    {
        if (first_seq[b[j]] != 2)
        {
            sorted[len_sorted++] = b[j];
        }
    }

    std::sort(sorted + 1, sorted + len_sorted);
    std::ofstream fisierOUT("interclasm.out");
    for (UL i = 1; i < len_sorted; ++i)
    {
        fisierOUT << sorted[i] << " ";
    }
}


// piece of shiyt.


// ID: #242.