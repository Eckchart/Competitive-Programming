#include <fstream>
#include <iostream>
#include <string>
/* 0 < N <= 2.000;
 * 0 < M * K < fibosir(n) length.
 */
unsigned long long N, M, K;


// Returns a string concatenated with the first 'q' Fibonacci numbers.
std::string fib_con(unsigned long long q)
{
    unsigned long long a = 1, b = 1, c = a + b;
    std::string res_str = "11";
    for (unsigned long long i = 3; i <= q; ++i)
    {
        res_str += std::to_string(c);
        a = b;
        b = c;
        c = a + b;
    }
    return res_str;
}


// Returns the index of the first digit of the resulting string.
unsigned long long index_digit(std::string str)
{
    unsigned long long i = 0, index;
    std::string cur_nr, max_nr;
    while (i <= M * K)
    {
        cur_nr = str.substr(i, i + K);
        if (i == 0 || cur_nr > max_nr)
        {
            max_nr = cur_nr;
            index = i;
        }
        i += K;
    }
    return index;
}


// Returns the resulting/requested string.
std::string res_str()
{
    // 'i' -> index of the first digit of our number;
    // 'i2' -> index of the first digit of the next number to be compared.
    unsigned long long nr_removed_sequences = index_digit(fib_con(N)) / K,
                       i = index_digit(fib_con(N)), i2 = K + K;
    std::string s = fib_con(N).substr(i, fib_con(N).length() - i);
    // Comparing numbers 2 by 2. If the first number is lower than
    // the second, we remove that first number and carry on until
    // we have removed the required number of sequences.
    std::string first_nr, second_nr;
    while (nr_removed_sequences != M)
    {
        if (i2 + K >= s.length())
        {
            // i.e. the very first 'K' digits will be the resulting number,
            // since if we get here, that means all other digits had to be
            // eliminated from the beginning.
            s = s.substr(0, K);
            break;
        }
        first_nr = s.substr(i2 - K, K), second_nr = s.substr(i2, K);
        if (std::stoull(first_nr) < std::stoull(second_nr))
        {
            // 'i2 - K' (and not simply 'i2') because it's the
            // first number we're removing, not the second one.
            s = s.erase(i2 - K, K);
            ++nr_removed_sequences;
        }
        else
        {
            // We only increase this if we haven't removed an element
            // from the resulting string, otherwise we'd just skip over
            // a number (not hard to see that).
            i2 += K;
        }
    }
    return s;
}

/*
void show()
{
    std::ifstream fisierIN("fibosir.in");
    std::ofstream fisierOUT("fibosir.out");
    while (fisierIN >> N >> M >> K)
    {
        if (N > 2) fisierOUT << res_str() << "\n";
        else fisierOUT << 1 << "\n";
    }
    fisierIN.close();
    fisierOUT.close();
}*/


int main()
{
    std::ifstream fisierIN("fibosir.in");
    fisierIN >> N >> M >> K;
    fisierIN.close();
    std::ofstream fisierOUT("fibosir.out");
    if (N > 2)
    {
        fisierOUT << res_str();
    }
    // We're trying to access indexes that
    // don't exist in the case that N <= 1.
    else
    {
        fisierOUT << 1;
    }
    fisierOUT.close();
    //std::cout << fib_con(N);
    return 0;
}

// careful how you go about testing for numbers when you have
// in the string stuff like "094" etc.

/*

12 5 2

length = 19
1123581321345589144

11 23 58 13 21 34 55 89 14 4  -> this
1 12 35 81 32 13 45 58 91 44  -> this

elim: 11 23 13 21 34
rem: (
    length = 9
    585 589 144
    581 321 144
)

*/

// str.erase(index_of_first_chr, nr_of_chrs_from_that_index_onwards...) {  [)  }
// ^^^this basically only displays the string without those "erased" chrs,
// while, if you display again afterwards that string, nothing has been 
// done to it, so in order to actually change it, you'd have to assign the
// string to be equal to str.erase(index, nr_chrs), 

// str.substr(index_of_first_chr, nr_of_chrs_from_that_index_onwards)   {  [)  }
// 