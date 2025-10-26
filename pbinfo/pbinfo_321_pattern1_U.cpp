#include <iostream>
typedef unsigned short US;
US n;
US ic, jc, dim;
US A[512][512];


/** 
 * @brief: (Recursively) marks the matrix with @param val as instructed
 * in the problem's description.
 * @param ic: line coordinate of center (of current matrix).
 * @param jc: column coordinate of center (of current matrix).
 * @param dim: dimension of current matrix (i.e. current matrix has size dim x dim).
 */
void mark(US ic, US jc, US dim, US val)
{
    if (val != 0)
    {
        A[ic][jc] = val;

        // Note: Need to do the '+1's because the (initial, entire) matrix
        // is of an odd dimension (rather than even).
        // TOP-RIGHT
        mark(ic - ((dim / 2) + 1), jc + (dim / 2) + 1, dim / 2, val - 1);
        // BOT-RIGHT
        mark(ic + (dim / 2) + 1, jc + (dim / 2) + 1, dim / 2, val - 1);
        // BOT-LEFT
        mark(ic + (dim / 2) + 1, jc - ((dim / 2) + 1), dim / 2, val - 1);
        // TOP-LEFT
        mark(ic - ((dim / 2) + 1), jc - ((dim / 2) + 1), dim / 2, val - 1);
    }
}


int main()
{
    std::cin >> n;
    dim = (1 << n) - 1;
    ic = jc = (dim / 2) + 1;
    mark(ic, jc, dim / 2, n);

    for (US i = 1; i <= dim; ++i)
    {
        for (US j = 1; j <= dim; ++j)
        {
            std::cout << A[i][j] << " ";
        }
        std::cout << "\n";
    }
}


// ID: #1952.