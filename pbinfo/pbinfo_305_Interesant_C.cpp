#include <fstream>
#include <cstring>
#include <string>
typedef unsigned short US;
/* p = 1, 2;
 * 2 <= N <= 200;
 * 1 <= len(str) <= 5.000.
 */
US p, N;
char str[5000], final_str[5000];
// Too much hassle to try and do it in a C-like way...
std::string strs[200];
bool is_subseq_pos[200];


// checks if y is a subSEQUENCE (don't confuse with
// substring) of x.
bool is_subseq(const std::string &x, const std::string &y)
{
    US len_x = x.length(), len_y = y.length();
    if (len_y > len_x)
    {
        return false;
    } 

    US nr_occs_found = 0;
    for (US i = 0, j = 0; i < len_x && j < len_y; ++i)
    {
        if (y[j] == x[i])
        {
            ++j;
            if (++nr_occs_found == len_y)
            {
                return true;
            }
        }
    }
    return false;
}


int main()
{
    std::ifstream fisierIN("interesant.in");
    fisierIN >> p >> N;
    // O(N + len(final_str)).
    if (p == 1)
    {
        for (US i = 0; i < N; ++i)
        {
            fisierIN >> str;
            US len_str = strlen(str), len_final_str = strlen(final_str);
            if (len_str > len_final_str)
            {
                // final_str = str
                strcpy(final_str, str);
            }
            else if (len_str == len_final_str &&
                    strcmp(str, final_str) == -1)
            {
                // final_str = str
                strcpy(final_str, str);
            }
        }

        std::ofstream fisierOUT("interesant.out");
        for (US i = 0; i < strlen(final_str); ++i)
        {
            fisierOUT << final_str[i];
        }
    }
    // ~O(N^2 * len(string to check against))?
    else
    {
        for (US i = 0; i < N; ++i)
        {
            fisierIN >> strs[i];
        }

        US nr_subseqs = 0;
        for (US i = 0; i < N; ++i)
        {
            for (US j = 0; j < N; ++j)
            {
                if (i != j && is_subseq_pos[j] == 0 && is_subseq(strs[i], strs[j]))
                {
                    is_subseq_pos[j] = 1;
                    ++nr_subseqs;
                }
            }
        }

        std::ofstream fisierOUT("interesant.out");
        fisierOUT << N - nr_subseqs << "\n";
        for (US i = 0; i < N; ++i)
        {
            if (!is_subseq_pos[i])
            {
                fisierOUT << strs[i] << "\n";
            }
        }
    }
}


// I reckon it's much better (i.e. faster) to do it with more static
// arrays stuff than std::vectors<> and std::find()...


// ID: #1620.
