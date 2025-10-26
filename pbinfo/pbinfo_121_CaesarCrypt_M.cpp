#include <fstream>
#include <string>  // std::getline + others
// 'option' -> either "encrypt" or "decrypt".
std::string text, option, encrypted_text = "",
            alphabet = "abcdefghijklmnopqrstuvwxyz";
int n;  // 1 <= n <= 100


// A modulo operator for negative dividends.
int mod(int dividend, int modulus)
{
    int modulo = dividend % modulus;
    return modulo >= 0 ? modulo : modulo + modulus;
}


int main()
{
    std::ifstream fisierIN("caesar.in");
    std::getline(fisierIN, text);
    fisierIN >> n >> option;
    fisierIN.close();
    if (option == "encrypt")
    {
        // C++11 feature; replaces 'for (unsigned i = 0; i < text.length(); ++i)'
        // and is similar with it. It's like if you did 'for i in mystring' in python!
        // You could also just do 'for (int i : text)' which would just replace
        // the current character with its respective ASCII code directly
        // (and store it in the variable 'i'), I reckon.
        for (char chr : text)
        {
            if (isalpha(chr))
            {
                // The index the character 'text[i]'
                // has in the 'alphabet' string.
                int index = alphabet.find(tolower(chr));
                // Not hard to see why it's '(index + n) % 26' and not
                // 'index + (n % 26)', if you think about it a little bit.
                // No need for the 'mod()' function here, since our dividend
                // is (obviously) never going to be negative.
                if (isupper(chr))
                {
                    encrypted_text += toupper(alphabet[(index + n) % 26]);
                }
                else
                {
                    encrypted_text += alphabet[(index + n) % 26];
                }
            }
            else
            {
                // If the current character is NOT a letter, we simply
                // add it to our encrypted text with no altercations.
                encrypted_text += chr;
            }
        }
    }
    else  // option = "decrypt"
    {
        for (char chr : text)
        {
            if (isalpha(chr))
            {
                // The index the character 'text[i]'
                // has in the 'alphabet' string.
                int index = alphabet.find(tolower(chr));
                if (isupper(chr))
                {
                    encrypted_text += toupper(alphabet[(mod((index - n), 26))]);
                }
                else
                {
                    encrypted_text += alphabet[mod((index - n), 26)];
                }
            }
            else
            {
                // If the current character is NOT a letter, we simply
                // add it to our encrypted text with no altercations.
                encrypted_text += chr;
            }
        }
    }
    std::ofstream fisierOUT("dbftbs.out");
    fisierOUT << encrypted_text;
    fisierOUT.close();
    return 0;
}


// ID: #2615.