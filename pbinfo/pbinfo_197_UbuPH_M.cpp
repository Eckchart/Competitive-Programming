#include <fstream>  // std::ofstream, std::ifstream
#include <iostream>
#include <queue>  // std::queue<>, queue.push(), queue.empty(), queue.front(), queue.pop()
#include <utility>  // std::pair<>, std::make_pair()
// 4 possible directions (N, E, S, W).
const int nr_dirs = 4;
const unsigned long max_nr_elems = 1000;
const int dx[] = { -1, 0, 1, 0 },
          dy[] = { 0, 1, 0, -1 };
/* 1 <= n, m <= 1.000;
 * 0 <= element of the matrix < 1.000.000.   
 */
unsigned n, m;
// + 2 because of bordering.
long A[max_nr_elems + 2][max_nr_elems + 2],
     B[max_nr_elems + 2][max_nr_elems + 2];
bool C[max_nr_elems + 1][max_nr_elems + 1];


void display(long q[][max_nr_elems + 2])
{
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            std::cout << q[i][j] << " ";
        }
        std::cout << "\n";
    }
    puts("\n");
}


struct Position
{
    int lin, col;
} init_pos, end_pos;  // i.e. initial position, end position


// The "outside" wall, that blocks
// us from exiting the matrix.
void border()
{
    // This is very logical if you work it out.
    for (unsigned i = 0; i <= n + 1; ++i)
    {
        A[i][0] = A[i][m + 1] = -1;
    }
    for (unsigned j = 0; j <= m + 1; ++j)
    {
        A[0][j] = A[n + 1][j] = -1;
    }
}


unsigned long lee()
{
    std::queue<std::pair<long, long>> Q;
    Q.push(std::make_pair(init_pos.lin, init_pos.col));
    // not necessary, although it's probably a tiny bit faster
    // and also more logical this way.
    C[init_pos.lin][init_pos.col] = 1;

    while (!Q.empty())
    {
        // "Extracting" the first element
        std::pair<long, long> cur_pos = Q.front();
        // and afterwards, deleting the first element (i.e. the
        // just-"extracted" element, since we "extracted" it
        // and don't need it anymore).
        Q.pop();

        // Here, we're checking for all (4, i.e. all 'nr_dirs') possible
        // directions, one by one, from N to W, clockwise.
        for (unsigned i = 0; i < nr_dirs; ++i)
        {
            // '.first' gives us the first element of the pair, the pair
            // variable being 'cur_pos' in our case, and '.first'
            // giving us the line position of the matrix, in this case.
            long new_line = cur_pos.first + dx[i];
            // '.second' gives us the second element of the pair, the pair
            // variable being 'cur_pos' in our case, and '.second'
            // giving us the column position of the matrix, in this case.
            long new_col = cur_pos.second + dy[i];

            // if neighbour is not visited (in this case, if a neighbour
            // is NOT visited (and JUST that, NOT that it ALSO is an
            // invalid position or ANYTHING ELSE) we have it NOTED/MARKED with 0).
            if (A[new_line][new_col] >= 0)
            {
                if (C[new_line][new_col] == 0)
                {
                    A[new_line][new_col] += A[cur_pos.first][cur_pos.second];
                    C[new_line][new_col] = 1;
                    // push (i.e. insert/place the pair) the pair onto the queue.
                    std::cout << "A:\n";
                    display(A);
                    std::cout << "B:\n";
                    display(B);
                    Q.push(std::make_pair(new_line, new_col));
                }
                else if (A[cur_pos.first][cur_pos.second] + B[new_line][new_col] < A[new_line][new_col])
                {
                    A[new_line][new_col] = A[cur_pos.first][cur_pos.second] + B[new_line][new_col];
                    std::cout << "A:\n";
                    display(A);
                    std::cout << "B:\n";
                    display(B);
                    // We basically put this (current) position in the queue again,
                    // to check if the values of this position's *neighbours* are indeed
                    // the minimum values possible (I THIINK).
                    std::cout << "cur_pos.first: " << cur_pos.first << ", " <<
                                 "cur_pos.second: " << cur_pos.second << ", " <<
                                 "new_line: " << new_line << ", " << new_col << "\n";
                    Q.push(std::make_pair(new_line, new_col));
                }
            }
        }
    }
    return A[end_pos.lin][end_pos.col];
}


int main()
{
    std::ifstream fisierIN("ubuph.in");
    fisierIN >> n >> m;
    border();
    for (unsigned i = 1; i <= n; ++i)
    {
        for (unsigned j = 1; j <= m; ++j)
        {
            fisierIN >> A[i][j];
            B[i][j] = A[i][j];
        }
    }
    fisierIN >> init_pos.lin >> init_pos.col >>
                end_pos.lin >> end_pos.col;
    fisierIN.close();

    std::ofstream fisierOUT("ubuph.out");
    fisierOUT << lee();
    fisierOUT.close();
    return 0;
}


// ID: #1871.