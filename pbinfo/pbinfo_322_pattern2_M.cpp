#include <iostream>
typedef unsigned short US;
typedef unsigned long UL;
UL n;
UL nr_per_line, s = 0;


/** 
 * @brief: gets the sum of the elements of a kind of matrix
 * described in the problem.
 * @param nr_per_line: represents the number of @param val - 1 on a single
 * line of the (kind of) matrix described in the problem (or above),
 * but only on a line where such a @param val *IS* present.
 */
void get_sum(US nr_per_line, US val)
{
    if (val != n + 1)
    {
        s += val * (nr_per_line + 1) * (nr_per_line + 1);
        get_sum(nr_per_line / 2, val + 1);
    }
}


int main()
{
    std::cin >> n;
    nr_per_line = (1 << n) - 1;
    get_sum(nr_per_line / 2, 1);

    std::cout << s;
}


// ID: #2543.