#include <math.h>


void FRadical(int n, int &x, int &y)
{
    int aux_x = sqrt(n), aux_y = 1;
    for (;;--aux_x)
    {
        aux_y = n / (aux_x * aux_x);
        if (aux_x * aux_x == n / (float) aux_y)
        {
            break;
        }
    }
    x = aux_x, y = aux_y;
}


// ID: #2975.