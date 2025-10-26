#include <fstream>
#include <ios>
#include <string>
using US = unsigned short;
using UL = unsigned long;
const UL MAX_SIZE = 900000;
US C, P;
UL N, K;
std::string str;
char str2[MAX_SIZE];


void get_higher_beg(UL &beg1, const UL &beg2)
{
    for (UL i = 0; i < P; ++i)
    {
        if (str2[beg1 + i] != str2[beg2 + i])
        {
            if (str2[beg1 + i] < str2[beg2 + i])
            {
                beg1 = beg2; 
            }
            return;
        }

    }
}


int main()
{
    std::ios::sync_with_stdio(0);
    std::ifstream fisierIN("aur.in");
    fisierIN.tie(0);

    fisierIN >> C >> N;
    str.reserve(MAX_SIZE);

    std::ofstream fisierOUT("aur.out");
    if (C == 1)
    {
        for (std::string cur_nr; N--;)
        {
            fisierIN >> cur_nr;
            str += cur_nr;
        }

        fisierOUT << str.size();
    }
    else if (C == 2)
    {
        fisierIN >> K;

        for (std::string cur_nr; N--;)
        {
            fisierIN >> cur_nr;
            str += cur_nr;
        }

        fisierOUT << str[--K];
    }
    else
    {
        fisierOUT.close();
        fisierIN >> P;

        UL i = 0;
        for (char cur_digit; fisierIN >> cur_digit; ++i)
        {
            str2[i] = cur_digit;
        }

        UL max_beg = 0;
        // 'i' is equal to strlen(str2) by this point.
        for (UL j = 0; j < i - P - 1; ++j)
        {
            // this is (way) faster than if we were to do it like:
            // max_nr = std::max(max_nr, std::stoull(str2.substr2(i, P)));
            get_higher_beg(max_beg, j + 1);
        }

        str2[max_beg + P] = '\0';
        std::ofstream fisierOUT("aur.out");
        fisierOUT << str2 + max_beg;
    }
}


// ID: #2978.