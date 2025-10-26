#include <fstream>
#include <string.h>  // for pbinfo (for strlen()); cstring also works
/* 1 <= n <= 100;
 * 0 <= strlen(s) <= 255.
 */
// 'h' -> height (i.e. nr of elements) of the (simulated) stack.
unsigned n, h = 0;
char s[255];
bool ok = 1;

int main()
{
    std::ifstream fisierIN("paranteze1.in");
    std::ofstream fisierOUT("paranteze1.out");
    fisierIN >> n;
    for (unsigned i = 0; i < n; ++i)
    {
        fisierIN >> s;
        for (unsigned j = 0; j < strlen(s); ++j)
        {
            if (s[j] == '(')
            {
                ++h;
            }
            else
            {
                if (h == 0)
                {
                    ok = 0;
                    break;
                }
                else
                {
                    --h;
                }
            }
        }
        // we need both conditions because 'ok' can be 1 and 'h'
        // can be > 0 if there are more '(' than ')', for example.
        if (ok && h == 0)
        {
            fisierOUT << 1 << "\n";
        }
        else
        {
            fisierOUT << 0 << "\n";
        }
        // Resetting.
        ok = 1;
        h = 0;
    }
    fisierIN.close();
    fisierOUT.close();
    return 0;
}


// ID: #848.