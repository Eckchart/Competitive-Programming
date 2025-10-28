#include <fstream>
#include <algorithm>
typedef short S;
typedef unsigned short US;
typedef long L;
typedef unsigned long UL;
const US nr_dirs = 4;
const S dx[] = {-1, 0, 1, 0},
        dy[] = {0, 1, 0, -1};
/* 1 <= M, N <= 1.000;
 * 1 <= K <= 100.
 */
US M, N, K;
US cur_area_val;
S last_val;
UL cur_perimeter, max_perimeter, tot_nr_enclaves;
bool is_enclave = true;
L A[1002][1002];


inline bool is_in_matrix(US& i, US& j)
{
    return i >= 1 && i <= M && j >= 1 && j <= N;
}


inline US my_abs(S a)
{
    return a > 0 ? a : -a;
}


void border()
{
    for (US i = 0; i <= M + 1; ++i)
    {
        A[i][0] = A[N + 1][i] = -1;
    }
    for (US j = 0; j <= N + 1; ++j)
    {
        A[0][j] = A[j][M + 1] = -1;
    }
}


void fill(US i, US j)
{
    for (US k = 0; k < nr_dirs; ++k) 
    {
        US new_line = i + dx[k];
        US new_col = j + dy[k];

        if (A[new_line][new_col] == cur_area_val)
        {
            A[new_line][new_col] = -A[new_line][new_col];
            fill(new_line, new_col);
        }
        else if (is_enclave)
        {
            // (if) it has ocean as neighbour (i.e. it's at the edge
            // of the 2d array, in some part of it).
            if (!is_in_matrix(new_line, new_col))
            {
                is_enclave = false;
            }
            else if (my_abs(A[new_line][new_col]) >= 1 &&
                     my_abs(A[new_line][new_col]) != cur_area_val)
            {
                if (!last_val)
                {
                    last_val = A[new_line][new_col];
                }
                // (if) it has more than 2 neighbouring countries.
                else if (last_val != A[new_line][new_col])
                {
                    is_enclave = false;
                }
                ++cur_perimeter;
            }
        }
    }
}


int main()
{
    std::ifstream fisierIN("enclave.in");
    fisierIN >> M >> N;
    border();
    for (US i = 1; i <= M; ++i)
    {
        for (US j = 1; j <= N; ++j)
        {
            fisierIN >> A[i][j];
        }
    }
    
    for (US i = 1; i <= M; ++i)
    {
        for (US j = 1; j <= N; ++j)
        {
            if (A[i][j] >= 1)
            {
                cur_area_val = A[i][j];
                A[i][j] = -A[i][j];
                fill(i, j);
                
                if (is_enclave)
                {
                    ++tot_nr_enclaves;
                    max_perimeter = std::max(max_perimeter, cur_perimeter);
                }
                // Resetting.
                cur_perimeter = last_val = 0;
                is_enclave = true;
            }
        }
    }
    
    std::ofstream fisierOUT("enclave.out");
    fisierOUT << tot_nr_enclaves << " " << max_perimeter;
}


// done
