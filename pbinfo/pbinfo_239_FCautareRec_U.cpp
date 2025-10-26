#include <iostream>

short cautar3e(unsigned short n, double X[], double v)
{
    for (unsigned i = 0; i < n; ++i)
    {
        if (X[i] == v)
        {
            return i;
        }
    }
    return -1;
}


// recursive version
short cautare(unsigned short n, double X[], double v)
{
    if (X[n - 1] != 0)
    {
        if (X[n - 1] == v)
        {
            return n - 1;
        }
        else
        {
            return cautare(n - 1, X, v);
        }
    }
    else
    {
        return -1;
    }
}


// ID: #1511.