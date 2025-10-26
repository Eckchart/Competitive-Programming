#include <iostream>
#include <cstring>
typedef unsigned short US;
char a[250], b[250];  // 1 <= len(a), len(b) <= 250
bool is_visited_char[256];
US nr_occ_char[256];


int main()
{
    std::cin >> a >> b;
    for (US i = 0; i < strlen(b); ++i)
    {
        for (US j = 0; j < strlen(a); ++j)
        {
            if (!is_visited_char[a[j]] && a[j] == b[i])
            {
                ++nr_occ_char[a[j]];
            }
        }
        is_visited_char[b[i]] = 1;
    }

    // making the result output be written in the order
    // the first string (i.e. string a) was written.
    for (US i = 0; i < strlen(a); ++i)
    {
        if (is_visited_char[a[i]])
        {
            for (US j = 0; j < nr_occ_char[a[i]]; ++i)
            {
                std::cout << a[i];
            }
        }
    }
}


// ID: #1335.