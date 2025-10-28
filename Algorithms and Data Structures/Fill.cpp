/// RECURSIVE VERSION.


const unsigned nr_dirs = 4;
const int dx[] = { -1, 0, 1,  0 },
          dy[] = {  0, 1, 0, -1 };
unsigned n, m;
int A[101][101];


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


void fill(int x, int y)
{
    for (int i = 0; i < nr_dirs; ++i)
    {
        int new_line = x + dx[i];
        int new_col = y + dy[i];

        if (A[new_line][new_col] > 0)
        {
            A[new_line][new_col] = A[x][y] + 1;
            fill(new_line, new_col);
        }
    }
}
