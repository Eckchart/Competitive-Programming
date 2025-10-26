#include <iostream>
typedef unsigned short US;
US n;
US ibeg = 1, jbeg = 1, iend, jend;
bool A[1025][1025];


/**
 * @brief: (Recursively) marks a matrix as instructed in the problem's description.
 * @param ibeg: line coordinate of top-left corner (of current matrix).
 * @param jbeg: column coordinate of top-left corner (of current matrix).  
 * @param iend: line coordinate of bot-right corner (of current matrix).
 * @param jend: column coordinate of bot-right corner (of current matrix).
 * @param dim: dimension of current matrix (i.e. current matrix has size dim x dim).
 */
void mark(US ibeg, US jbeg, US iend, US jend, US dim)
{
    if (dim != 0)
    {
        for (US i = ibeg; i <= iend; ++i)
        {
            for (US j = jbeg; j <= jend; ++j)
            {
                A[i][j] = 1;
            }
        }
        
        // RIGHT
        mark(ibeg, jbeg + dim, iend - dim / 2, jend + dim / 2, dim / 2);
        // DOWN
        mark(ibeg + dim, jbeg, iend + dim / 2, jend - dim / 2, dim / 2);
        // RIGHT + DOWN
        mark(ibeg + dim, jbeg + dim, iend + dim / 2, jend + dim / 2, dim / 2);
    }
}


int main()
{
    std::cin >> n;
    n = (1 << n);
    iend = jend = n / 2;
    mark(ibeg, jbeg, iend, jend, n / 2);

    for (US i = 1; i <= n; ++i)
    {
        for (US j = 1; j <= n; ++j)
        {
            std::cout << A[i][j] << " ";
        }
        std::cout << "\n";
    }
}


// ID: #845.