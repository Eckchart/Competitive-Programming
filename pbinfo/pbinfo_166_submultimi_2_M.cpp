#include <iostream>
// 1 <= k <= r <= n <= 100
unsigned n, k, r, cur_first_elem, first_subset = 0, sec_subset = 0;
unsigned A[100];


// Returns the first element of the subset with the index 'index'.
unsigned long first_elem(unsigned index)
{
    if (index == 1)
    {
        return 0;
    }
    else
    {
        return first_elem(index - 1) + index - 1;
    }
}


int main()
{
    std::cin >> n >> k >> r;
    // Obvious.
    std::cout << n / 2 << "\n";
    cur_first_elem = first_elem(k);
    for (unsigned i = 0; i < k; ++i)
    {
        first_subset += cur_first_elem + i;
    }
    cur_first_elem = first_elem(r);
    for (unsigned i = 0; i < r; ++i)
    {
        sec_subset += cur_first_elem + i;
        A[i] = cur_first_elem + i;
    }
    std::cout << (first_subset + sec_subset) / (k + r) << "\n";
    for (unsigned i = 0, q = 0; q < r; i += 2, q += 3)
    {
        if (r - q >= 3)
        {
            std::cout << A[i] << " " << A[i + 1] << " ";
            // '(i + 2)' and not just 'i' because we begin with 'i' as 0.
            std::cout << A[r - (i + 2) / 2] << " ";
        }
        else
        {
            for (unsigned x = i, y = 0; y < r - q; ++x, ++y)
            {
                std::cout << A[x] << " ";
            }
        }
    }
    return 0;
}


// ID: #2999.