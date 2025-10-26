#include <iostream>
#include <stack>
/* 1 <= n <= 1.000;
 * 1 <= nr < 1.000. 
 */
unsigned n, nr;
std::stack<unsigned> side_length, index;

int main()
{
    std::cin >> n;
    for (unsigned i = 1; i <= n; ++i)
    {
        std::cin >> nr;
        if (i == 1 || nr <= side_length.top())
        {
            side_length.push(nr);
            index.push(i);
        }
        else
        {
            while (!side_length.empty() && nr > side_length.top())
            {
                side_length.pop();
                index.pop();
            }
            index.push(i);
            side_length.push(nr);
        }
    }

    std::cout << index.size() << "\n";
    std::stack<unsigned> aux_index;
    unsigned aux_index_size = 0;
    while (index.size())
    {
        aux_index.push(index.top());
        index.pop();
        ++aux_index_size;
    }
    while (aux_index_size != 0)
    {
        std::cout << aux_index.top() << " ";
        aux_index.pop();
        --aux_index_size;
    }
    return 0;
}


// ID: #877.