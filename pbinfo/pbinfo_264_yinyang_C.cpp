#include <fstream>
#include <utility>
typedef unsigned short US;
US N, M;  // 1 <= N, M <= 100
US nr_min_moves = 0;
US A[100][100];


void check_lines();
void check_cols(); 
void switch_line(US a, US b);
void switch_col(US a, US b);
bool there_exists_solution();


int main()
{
    std::ifstream fisierIN("yinyang.in"); 
    fisierIN >> N >> M;
    for (US i = 0; i < N; ++i)
    {
        for (US j = 0; j < M; ++j)
        {
            fisierIN >> A[i][j];
        }
    }

    std::ofstream fisierOUT("yinyang.out");
    if (there_exists_solution())
    {
        check_lines();
        check_cols();

        fisierOUT << nr_min_moves;
    }
    else
    {
        fisierOUT << -1;
    }
}


bool there_exists_solution()
{
    // ok1 -> first relation was > (higher than)
    // ok2 -> first relation was < (less than)
    bool ok1 = false, ok2 = false;
    US i1, i2, j;

    // Verify A[L1][x], A[L2][x] for every column 0 <= x < M, and every
    // line 0 <= L1, L2 < N, with L1 != L2.
    // In our case, L1 = i1, L2 = i2 and x = j.
    for (i1 = 0; i1 < N - 1; ++i1)
    {
        for (i2 = i1 + 1; i2 < N; ++i2, ok1 = ok2 = false)
        {
            for (j = 0; j < M; ++j)
            {
                if (A[i1][j] > A[i2][j])
                {
                    if (ok2)
                    {
                        return false;
                    }
                    ok1 = true;
                }
                else if (A[i1][j] < A[i2][j])
                {
                    if (ok1)
                    {
                        return false;
                    }
                    ok2 = true;
                }
            }
        }
    }
    
    ok1 = ok2 = false;  // Setting to default value.
    US j1, j2, i;

    // Verify A[x][C1], A[x][C2] for every line 0 <= x < N, and every
    // column 0 <= C1, C2 < M, with C1 != C2.
    // In our case, C1 = j1, C2 = j2 and x = i.
    for (j1 = 0; j1 < M - 1; ++j1)
    {
        for (j2 = j1 + 1; j2 < M; ++j2, ok1 = ok2 = false)
        {
            for (i = 0; i < N; ++i)
            {
                if (A[i][j1] > A[i][j2])
                {
                    if (ok2)
                    {
                        return false;
                    }
                    ok1 = true;
                }
                else if (A[i][j1] < A[i][j2])
                {
                    if (ok1)
                    {
                        return false;
                    }
                    ok2 = true;
                }
            }
        }
    }
    return true;
}


void switch_line(US a, US b)
{
    for (US j = 0; j < M; ++j)
    {
        std::swap(A[a][j], A[b][j]);
    }
}


void switch_col(US a, US b)
{
    for (US i = 0; i < N; ++i)
    {
        std::swap(A[i][a], A[i][b]);
    }
}


void check_lines()
{
    for (US i1 = 0, i2 = 1; i2 < N; ++i1, ++i2)
    {
        for (US j = 0; j < M; ++j)
        {
            if (A[i1][j] > A[i2][j])
            {
                switch_line(i1, i2);
                ++nr_min_moves;
                check_lines();
            }
        }
    }
}


void check_cols()
{
    for (US j1 = 0, j2 = 1; j2 < M; ++j1, ++j2)
    {
        for (US i = 0; i < N; ++i)
        {
            if (A[i][j1] > A[i][j2])
            {
                switch_col(j1, j2);
                ++nr_min_moves;
                check_cols();
            }
        }
    }
}


// ID: #2966.