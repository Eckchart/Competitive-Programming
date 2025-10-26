#include <fstream>
#include <string>  // std::getline + others
std::string text, key, padded_zeroes = "";


// Converts a number 'n' to base 2 (i.e. to binary).
std::string binary(int n)
{
    int binary_number = 0, i = 1;
    while (n != 0)
    {
        binary_number += (n % 2) * i;
        n /= 2, i *= 10;
    }
    return std::to_string(binary_number);
}


int main()
{
    std::ifstream fisierIN("xorcrypt.in");
    std::getline(fisierIN, text);
    std::getline(fisierIN, key);
    fisierIN.close();
    std::ofstream fisierOUT("xorcrypt.out");
    for (unsigned i = 0; i < text.length(); ++i)
    {
        // Converting cur chr to ASCII code.
        int ascii_text_chr = text[i], ascii_key_chr = key[i];
        // The encryption itself.
        std::string xor_encryption = binary(ascii_text_chr ^ ascii_key_chr);
        // Required padded zeroes! (it doesn't work without them.)
        for (unsigned k = 0; k < 8 - xor_encryption.length(); ++k)
        {
            padded_zeroes += "0";
        }
        // Outputting the encryption, in binary form.
        fisierOUT << padded_zeroes + xor_encryption << " ";
        padded_zeroes = "";  // Resetting.
    }
    fisierOUT.close();
    return 0;
}

/* NOTE:
 * You need the parentheses so that C++ doesn't interpret the operator
 * '<<' as an operand of '^' (or something like that, I reckon).
 * Like this -> 'std::cout << (a ^ b)';
 */

/* Also, here's another pretty nifty solution:

#include <fstream>
#include <bitset>
#include <string>
using File = std::fstream;

File in, out;
std::string text, key;
char xored;

int main()
{
    in.open("xorcrypt.in", File::in);
    out.open("xorcrypt.out", File::out | File::trunc);

    std::getline(in, text);
    std::getline(in, key);

    for (std::string::size_type i = 0; i < text.size(); ++i)
    {
        xored = text[i] ^ key[i];

        out << std::bitset<8>(xored) << ' ';
    }
    return 0;
}

 */


// ID: #3101.