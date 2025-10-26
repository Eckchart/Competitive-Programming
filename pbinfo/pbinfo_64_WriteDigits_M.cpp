#include <iostream>
#include <string>
unsigned long long n;  // 1 <= n <= pow(10, 10)


void zoom()
{
    std::string s = std::to_string(n);
    for (unsigned k = 0; k < s.length(); ++k)
    {
        switch (s[k] - '0')
        {
        case 0:
            for (unsigned i = 0; i < 5; ++i)
            {
                for (unsigned j = 0; j < 5; ++j)
                {
                    if (i == 0 || i == 4)
                    {
                        // `'@'` works too (for every one).
                        std::cout << "@";
                    }
                    else if (j == 0 || j == 4)
                    {
                        std::cout << "@";
                    }
                    else
                    {
                        std::cout << " ";
                    }
                }
                std::cout << "\n";
            }
            std::cout << "\n";
            continue;

        case 1:
            for (unsigned i = 0; i < 5; ++i)
            {
                for (unsigned j = 0; j < 5; ++j)
                {
                    if (j == 2)
                    {
                        std::cout << "@";
                    }
                    else if (i == 1 && j == 1)
                    {
                        std::cout << "@";
                    }
                    else if (i == 4)
                    {
                        std::cout << "@";
                    }
                    else
                    {
                        std::cout << " ";
                    }
                }
                std::cout << "\n";
            }
            std::cout << "\n";
            continue;

        case 2:
            for (unsigned i = 0; i < 5; ++i)
            {
                for (unsigned j = 0; j < 4; ++j)
                {
                    if (i == 0 && j == 4)
                    {
                        std::cout << " ";
                    }
                    else if (i == 0 || i == 4)
                    {
                        std::cout << "@";
                    }
                    else if (i == 1 && j == 0)
                    {
                        std::cout << "@";
                    }
                    else if (i == 4 - j)
                    {
                        std::cout << "@";
                    }
                    else
                    {
                        std::cout << " ";
                    }
                }
                std::cout << "\n";
            }
            std::cout << "\n";
            continue;

        case 3:
            for (unsigned i = 0; i < 5; ++i)
            {
                for (unsigned j = 0; j < 5; ++j)
                {
                    if (i == 0 || i == 2 || i == 4)
                    {
                        std::cout << "@";
                    }
                    else if (j == 4)
                    {
                        std::cout << "@";
                    }
                    else
                    {
                        std::cout << " ";
                    }
                }
                std::cout << "\n";
            }
            std::cout << "\n";
            continue;

        case 4:
            for (unsigned i = 0; i < 5; ++i)
            {
                for (unsigned j = 0; j < 5; ++j)
                {
                    if (j == 4)
                    {
                        std::cout << "@";
                    }
                    else if (i == 2)
                    {
                        std::cout << "@";
                    }
                    else if ((j == 0) && (i == 0 || i == 1))
                    {
                        std::cout << "@";
                    }
                    else
                    {
                        std::cout << " ";
                    }
                }
                std::cout << "\n";
            }
            std::cout << "\n";
            continue;

        case 5:
            for (unsigned i = 0; i < 5; ++i)
            {
                for (unsigned j = 0; j < 5; ++j)
                {
                    if (i == 0 || i == 2 || i == 4)
                    {
                        std::cout << "@";
                    }
                    else if ((j == 0 && i == 1) || (j == 4 && i == 3))
                    {
                        std::cout << "@";
                    }
                    else
                    {
                        std::cout << " ";
                    }
                }
                std::cout << "\n";
            }
            std::cout << "\n";
            continue;

        case 6:
            for (unsigned i = 0; i < 5; ++i)
            {
                for (unsigned j = 0; j < 5; ++j)
                {
                    if (i == 0 || i == 2 || i == 4)
                    {
                        std::cout << "@";
                    }
                    else if (((j == 0) && (i == 1 || i == 3)) || (j == 4 && i == 3))
                    {
                        std::cout << "@";
                    }
                    else
                    {
                        std::cout << " ";
                    }
                }
                std::cout << "\n";
            }
            std::cout << "\n";
            continue;

        case 7:
            for (unsigned i = 0; i < 5; ++i)
            {
                for (unsigned j = 0; j < 5; ++j)
                {
                    if (i == 0 && j != 4)
                    {
                        std::cout << "@";
                    }
                    else if ((i == 2) && (j == 2 || j == 4))
                    {
                        std::cout << "@";
                    }
                    else if (j == 3)
                    {
                        std::cout << "@";
                    }
                    else
                    {
                        std::cout << " ";
                    }
                }
                std::cout << "\n";
            }
            std::cout << "\n";
            continue;

        case 8:
            for (unsigned i = 0; i < 5; ++i)
            {
                for (unsigned j = 0; j < 5; ++j)
                {
                    if (i == 0 || i == 2 || i == 4)
                    {
                        std::cout << "@";
                    }
                    else if (((j == 0) && (i == 1 || i == 3)) ||
                        ((j == 4) && (i == 1 || i == 3)))
                    {
                        std::cout << "@";
                    }
                    else
                    {
                        std::cout << " ";
                    }
                }
                std::cout << "\n";
            }
            std::cout << "\n";
            continue;

        // I did this case alone, since I do believe
        // it's wrong in the official solution (or something).
        case 9:
            for (unsigned i = 0; i < 5; ++i)
            {
                for (unsigned j = 0; j < 5; ++j)
                {
                    if (i == 0 || i == 2)
                    {
                        std::cout << "@";
                    }
                    else if ((i == 1) && (j == 0 || j == 4))
                    {
                        std::cout << "@";
                    }
                    else if (i > 2 && j == 4)
                    {
                        std::cout << "@";
                    }
                    else
                    {
                        std::cout << " ";
                    }
                }
                std::cout << "\n";
            }
            std::cout << "\n";
            continue;
        }
    }
}


int main()
{
    std::cin >> n;
    zoom();
    return 0;
}

// Official solution.


// ID: #2911.
