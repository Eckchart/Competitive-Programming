#include <fstream>
#include <queue>  // std::queue, queue.front(), queue.pop(), queue.empty(), queue.push()
#include <utility>  // std::pair, std::make_pair()
const unsigned nr_dirs = 4;
const int dx[] = { -1, 0, 1, 0 },
          dy[] = { 0, 1, 0, -1 };
/* 1 <= n <= 175;
 * 1 <= m < n * n.
 */
unsigned n, m;
// we also take bordering into account when choosing the dimensions of 'A'
// (otherwise (if we hadn't / didn't have to take(n) bordering into
// account) we would've had 'A[176][176]', since we begin at index 1).
int A[177][177];


struct Position
{
    unsigned lin, col;
} init_pos, end_pos;


inline void border()
{
    for (unsigned i = 0; i <= n + 1; ++i)
    {
        A[i][0] = A[0][i] = A[i][n + 1] = A[n + 1][i] = -1;
    }
}


int lee()
{
    // make a queue
    std::queue<std::pair<unsigned, unsigned>> Q;
    // push/insert the starting value in the queue
    Q.push(std::make_pair(init_pos.lin, init_pos.col));
    // for this problem, we need the value of the starting position to be 1 (and not 0)
    // (which perhaps is similar to starting indexing at 1 vs. starting indexing at 0).
    A[init_pos.lin][init_pos.col] = 1;

    // We should basically visit every possible position in this
    // *while* block, or until we get to 'A[end_pos.lin][end_pos.col]'.
    while (!Q.empty() && A[end_pos.lin][end_pos.col] == 0)
    {
        // "Extracting" the first element.
        std::pair<unsigned, unsigned> cur_pos = Q.front();
        // and afterwards, deleting the first element (i.e. the
        // just-"extracted" element, since we "extracted" it
        // and don't need it anymore).
        Q.pop();

        // Here, we're checking for all (4, i.e. all 'nr_dirs') possible
        // directions, one by one, from N to W, clockwise.
        for (unsigned i = 0; i < nr_dirs; ++i)
        {
            // '.first' gives us the first element of the pair, the pair
            // variable being 'cur_pos' by default, and '.first'
            // giving us the line position of the matrix, by default.
            unsigned new_line = cur_pos.first + dx[i];
            // '.second' gives us the second element of the pair, the pair
            // variable being 'cur_pos' by default, and '.second'
            // giving us the column position of the matrix, by default. 
            unsigned new_col = cur_pos.second + dy[i];

            // if neighbour is not visited.
            if (A[new_line][new_col] == 0)
            {
                // "mark" the neighbour as one (1) more than the current position.
                A[new_line][new_col] = A[cur_pos.first][cur_pos.second] + 1;
                // push (i.e. insert/place the pair) the pair onto the queue.
                Q.push(std::make_pair(new_line, new_col));
            }
        }
    }
    // return the value of our end position;
    return A[end_pos.lin][end_pos.col];
}


int main()
{
    std::ifstream fisierIN("alee.in");
    fisierIN >> n >> m;
    border();
    for (unsigned line, col, i = 0; i < m; ++i)
    {
        fisierIN >> line >> col;
        // mark the position where we have trees as
        // an invalid position (i.e. with -1 cuz y not).
        A[line][col] = -1;
    }
    fisierIN >> init_pos.lin >> init_pos.col;
    fisierIN >> end_pos.lin >> end_pos.col;
    fisierIN.close();
    std::ofstream fisierOUT("alee.out");
    fisierOUT << lee();
    fisierOUT.close();
    return 0;
}


// ID: #2167.