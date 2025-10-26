#include <fstream>
#include <iostream>
typedef unsigned U;
// 1 <= NUMBER OF CHARACTERS of given sequence <= 60.000,
// therefore, the maximum number of 1's and 0's would be
// more like 60.000 * 8 = 240.000, if I understood it correctly
// this time... (anyway, this does mean 'text' should be of
// dimension at least ~60003, and not ~7503, as originally thought).
char s;
U text[60010];


U my_pow(U a, U b)
{
    U res = 1;
    for (U i = 1; i <= b; ++i, res *= a);
    return res;
}


// converts from base 2 to base 10.
U bin_to_int(char cur_code[8])
{
    U nr = 0, nr_ones = 0;
    for (short i = 7; i >= 0; --i)
    {
        nr += (cur_code[i] - '0') * my_pow(2, 7 - i);
        if (cur_code[i] - '0')
        {
            ++nr_ones;
        }
    }
    if (nr_ones % 2 != 0)
    {
        return false;
    }
    if (cur_code[0] - '0')
    {
        return nr - 128;  // 128 = 2^7
    }
    return nr;
}


int main()
{
    text[0] = 'D', text[1] = 'A', text[2] = '\n';
    char cur_parity_bit, cur_code[8];
    U nr, text_index = 3;
    bool ok = true;
    
    std::ifstream fisierIN("paritate.in");
    std::ofstream fisierOUT("paritate.out");
    // since s is a char (and not char* or char[]) type, we'll actually
    // read the input text character by character (and when there
    // are no more characters to read, the stream (i.e. fisierIN)
    // will return 'false', thus exiting the 'for').
    for (U i = 0; fisierIN >> s; ++i)
    {
        cur_code[i % 8] = s;
        if (i % 8 == 7)
        {
            nr = bin_to_int(cur_code);
            if (nr && ok)
            {
                if (nr == 10)
                {
                    text[text_index++] = '\n';
                }
                else
                {
                    text[text_index++] = nr;
                }
            }
            else
            {
                if (ok)
                {
                    fisierOUT << "NU\n";
                    ok = false;
                }
                if (nr == 0)
                {
                    fisierOUT << i / 8 << " ";
                }
            }
        }
    }
    std::cout << text_index;
    if (ok)
    {
        for (U i = 0; i < text_index; ++i)
        {
            fisierOUT << (char)text[i];
        }
    }
}

// the bits should be counted 8 by 8, so for example
// we identify the character with the ascii code 10
// by the binary number '00001010', and not '1010'
// (i.e. we also take into account the insignificant zeroes).


// ID: #1575.