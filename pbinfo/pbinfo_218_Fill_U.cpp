#include <fstream>
const unsigned nr_dirs = 4;
const int dx[] = { -1, 0, 1,  0 },
          dy[] = {  0, 1, 0, -1 };
unsigned n, m;  // 1 <= n, m <= 100
unsigned cur_nr_of_area = 1;
unsigned A[102][102];


void border()
{
    for (unsigned i = 0; i <= n + 1; ++i)
    {
        A[i][0] = A[i][m + 1] = -1;
    }
    for (unsigned j = 0; j <= m + 1; ++j)
    {
        A[0][j] = A[n + 1][j] = -1;
    }
}


void fill(unsigned x, unsigned y)
{
    for (unsigned i = 0; i < nr_dirs; ++i)
    {
        int new_line = x + dx[i];
        int new_col = y + dy[i];
        if (A[new_line][new_col] == 1)
        {
            A[new_line][new_col] = cur_nr_of_area;
            fill(new_line, new_col);
        }
    }
}


int main()
{
    std::ifstream fisierIN("fill.in");
    fisierIN >> n >> m;
    border();
    for (unsigned i = 1; i <= n; ++i)
    {
        for (unsigned j = 1; j <= m; ++j)
        {
            fisierIN >> A[i][j];
        }
    }
    fisierIN.close();

    for (unsigned i = 1; i <= n; ++i)
    {
        for (unsigned j = 1; j <= m; ++j)
        {
            if (A[i][j] == 1)
            {
                ++cur_nr_of_area;
                fill(i, j);
            }
        }
    }

    std::ofstream fisierOUT("fill.out");
    fisierOUT << cur_nr_of_area - 1;
    fisierOUT.close();
    return 0;
}

// (Important) NOTE: bordering is *futile* and redundant
// for this problem.


// ID: #837.