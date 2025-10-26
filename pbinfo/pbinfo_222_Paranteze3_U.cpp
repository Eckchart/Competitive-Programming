// std::ifstream, std::ofstream, ifstream.close(), ofstream.close()
#include <fstream>
#include <stack>  // std::stack<>
#include <cstring>  // strlen()
unsigned n;  // 1 <= n <= 100
char s[256];
std::stack<char> parens;
bool ok = true;


void empty_stack()
{
    while (!parens.empty())
    {
        parens.pop();
    }
}


int main()
{
    std::ifstream fisierIN("paranteze3.in");
    std::ofstream fisierOUT("paranteze3.out");
    fisierIN >> n;
    // (I hope this is correct) "Clearing"/Eliminating the now-empty
    // line of the buffer/stream (since we read 'n' above from it).
    // Doesn't really work correctly if you don't do it like this...,
    // even if it gets you 100 points the other way...
    fisierIN.getline(s, 256);
    for (unsigned i = 0; i < n; ++i)
    {
        fisierIN.getline(s, 256);

        for (unsigned j = 0; j < strlen(s); ++j)
        {
            if (s[j] == '(')
            {
                parens.push('(');
            }
            else if (s[j] == ')')
            {
                if (parens.empty() || parens.top() == '[')
                {
                    ok = false;
                    empty_stack();
                    break;
                }
                else
                {
                    parens.pop();
                }
            }
            else if (s[j] == '[')
            {
                parens.push('[');
            }
            else
            {
                if (parens.empty())
                {
                    ok = false;
                    empty_stack();
                    break;
                }
                else
                {
                    parens.pop();
                }
            }
        }

        if (ok && parens.empty())
        {
            fisierOUT << 1 << "\n";
        }
        else
        {
            fisierOUT << 0 << "\n";
        }

        ok = true;  // Resetting.
    }
    fisierIN.close();
    fisierOUT.close();
    return 0;
}


// ID: #852.