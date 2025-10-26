#include <fstream>
//#include <math.h>  --->>> SEE BOTTOM.
/* 1 <= m <= 1.000;
 * 1 <= n <= 1.000;
 * 1 <= k <= 1.000;
 * number of tiles in a container <= 5.000.
 */
unsigned m, n, K;
unsigned cur_area_sum, M = 0, S = 0;
unsigned A[1001][1001], s[1001][1001];
unsigned B[1001][5];


struct Position
{
    unsigned lin1, col1, lin2, col2;
} pos;


bool is_prime(unsigned a)
{
    if (a == 2 || a == 3)
    {
        return true;
    }
    else if (a % 2 == 0 || a % 3 == 0 || a < 2)
    {
        return false;
    }
    else if (a < 10)
    {
        return true;
    }
    else
    {
        unsigned i = 5;
        for (; i * i <= a && a % i != 0 && a % (i + 2) != 0; i += 6);
        if (i * i <= a)
        {
            return false;
        }
        return true;
    }
}


// Clearing (i.e. making 0) the black tiles
// which don't have a sensor.
// Also solving a).
unsigned clear_tiles()
{
    bool found_first_sensor = false;

    for (unsigned i = 1; i <= m; ++i)
    {
        for (unsigned j = 1; j <= n; ++j)
        {
            if (is_prime(A[i][j]))
            {
                if (found_first_sensor)
                {
                    A[i][j] = 0;
                }
                else
                {
                    S += A[i][j];
                    found_first_sensor = true;
                }
            }
        }
        found_first_sensor = false;  // Resetting.
    }
    return S;
}


void construct_partial_sum_matrix()
{
    for (unsigned i = 1; i <= m; ++i)
    {
        for (unsigned j = 1; j <= n; ++j)
        {
            s[i][j] = A[i][j] + s[i - 1][j] + s[i][j - 1] - s[i - 1][j - 1];
        }
    }
}


inline void cur_area_quant(unsigned is, unsigned js, unsigned ij, unsigned jj)
{
    cur_area_sum = s[ij][jj] + s[is - 1][js - 1] - s[is - 1][jj] - s[ij][js - 1];
}


int main()
{
    std::ifstream fisierIN("macara.in");
    fisierIN >> m >> n;
    for (unsigned i = 1; i <= m; ++i)
    {
        for (unsigned j = 1; j <= n; ++j)
        {
            fisierIN >> A[i][j];
        }
    }

    // a)
    std::ofstream fisierOUT("macara.out");
    fisierOUT << clear_tiles() << "\n";

    construct_partial_sum_matrix();

    // b)
    fisierIN >> K;
    for (unsigned i = 1; i <= K; ++i)
    {
        fisierIN >> pos.lin1 >> pos.col1 >> pos.lin2 >> pos.col2;
        cur_area_quant(pos.lin1, pos.col1, pos.lin2, pos.col2);
        if (cur_area_sum >= M)
        {
            B[i - 1][0] = pos.lin1, B[i - 1][1] = pos.col1;
            B[i - 1][2] = pos.lin2, B[i - 1][3] = pos.col2;
            B[i - 1][4] = i;
            M = cur_area_sum;
        }
    }
    fisierIN.close();
    fisierOUT << M << "\n";

    // c)
    for (unsigned i = 0; i < K; ++i)
    {
        cur_area_quant(B[i][0], B[i][1], B[i][2], B[i][3]);
        if (cur_area_sum == M)
        {
            for (unsigned j = 0; j <= 4; ++j)
            {
                fisierOUT << B[i][j] << " ";
            }
            fisierOUT << "\n";
        }
    }
    fisierOUT.close();
    return 0;
}


// *IMPORTANT NOTE*: what the astounding difference between using a(n) (imported)
// library function vs *NOT* using it can mean... (i.e. it gives 95 points
// if you use floor(sqrt(i)) in the 'for' block, but 100 if you *don't*)

// Note2: this kind of is a problem where seemingly trivial details actually
// matter a lot and make the difference between a correct solution, with 100
// points, and an incorrect one (with < 100 points, maybe even << 100 points).

// Note3: for some additional optimisation, you could maybe try to define
// globally a unique variable 'i' and 'j'; it is obvious how that would help
// optimise the program.

// Note4: having everything (i.e. every variable and type of non-void function)
// as type 'int' ALSO works (i.e. gives 100 points).


// ID: #2564.
