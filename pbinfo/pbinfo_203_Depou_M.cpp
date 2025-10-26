#include <iostream>
#include <stack>  // std::stack<>
#include <utility>  // std::pair<>, std::make_pair()
#include <queue>  // std::queue<>, std::front(), std::pop()
/* 1 <= n <= 1.000;
 * 1 <= nr <= n (i.e. 'nr' takes all the values
 * from 1 to n (inclusive for both)).
 */
unsigned n, nr, i, elems_a, elems_b = 0, next_nr = 1;
bool ok = true;
std::stack<unsigned> a, b, c;
std::queue<std::pair<char, char>> operations;


int main()
{
    std::cin >> n;
    for (unsigned i = 0; i < n; ++i)
    {
        std::cin >> nr;
        a.push(nr);
    }
    elems_a = n;
    for (i = 0; a.top() != next_nr; ++i)
    {
        b.push(a.top());
        operations.push(std::make_pair('A', 'B'));
        a.pop();
        ++elems_b;
        --elems_a;
    }
    c.push(next_nr++);
    operations.push(std::make_pair('A', 'C'));
    a.pop();
    --elems_a;

    while (ok && (elems_a || elems_b))
    {
        ok = false;  // Resetting (kind of).
        // A -> C
        if (elems_a && a.top() == next_nr)
        {
            ok = true;
            c.push(next_nr++);
            a.pop();
            operations.push(std::make_pair('A', 'C'));
            ++i;
            --elems_a;
        }
        // B -> C
        else if (elems_b && b.top() == next_nr)
        {
            ok = true;
            c.push(next_nr++);
            b.pop();
            operations.push(std::make_pair('B', 'C'));
            ++i;
            --elems_b;
        }
        // A -> B
        else if (elems_a)
        {
            ok = true;
            b.push(a.top());
            a.pop();
            operations.push(std::make_pair('A', 'B'));
            ++i;
            --elems_a;
            ++elems_b;
        }
    }

    if (ok)
    {
        // i + 1 because we begin with i from  0.
        std::cout << i + 1 << "\n";
        for (unsigned q = 0; q < i; ++q)
        {
            std::cout << operations.front().first << " " << operations.front().second << "\n";
            operations.pop();
        }
        std::cout << operations.front().first << " " << operations.front().second;
    }
    else
    {
        std::cout << 0;
    }
    return 0;
}


// ID: #870.