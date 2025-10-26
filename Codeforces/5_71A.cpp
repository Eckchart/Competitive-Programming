#include <iostream>
#include <cstring>
typedef unsigned short US;
US n;
char str[101];


int main()
{
    std::cin >> n;
    for (US i = 0; i < n; ++i)
    {
        std::cin >> str;
        if (strlen(str) > 10)
        {
            std::cout << str[0] << strlen(str) - 2 << str[strlen(str) - 1] << "\n";
        }
        else
        {
            std::cout << str << "\n";
        }
    }
}


// ID: #71A.
