#include <queue>  // std::queue<>, queue.push(), queue.empty(), queue.front(), queue.pop()
#include <utility>  // std::pair<>, std::make_pair()
unsigned A[100][100];  // some example matrix with some example values (dimensions)
// matrix is of height 'n' and width 'm' (i.e. 'n' lines and 'm' columns).
unsigned n, m;
// for this case, we have four possible directions:
// 'North, East, South, West'.
const int nr_dirs = 4;
// direction vectors.
const int dx[] = { -1, 0, 1, 0 },
          dy[] = { 0, 1, 0, -1 };


struct Position
{
    int lin, col;
} init_pos, end_pos;  // i.e. initial position, end position


// The "outside" wall, that blocks
// us from exiting the matrix.
inline void border()
{
    // 'n' -> number of lines of the example matrix A;
    // 'm' -> number of columns of the example matrix A.

    // [0][j] -> N;
    // [i][m + 1] -> E;
    // [n + 1][j] -> S;
    // [i][0] -> W. 

    // West-East
    for (unsigned i = 0; i <= n + 1; ++i)
    {
        A[i][0] = A[i][m + 1] = -1;
    }
    // North-South
    for (unsigned j = 0; j <= m + 1; ++j)
    {
        A[0][j] = A[n + 1][j] = -1;
    }
}


unsigned long long lee()
{
    // make a queue
    std::queue<std::pair<long, long>> C;
    // push/insert the starting value in the queue
    C.push(std::make_pair(init_pos.lin, init_pos.col));

    // We should basically visit every possible position in this
    // *while* block, or until we get to 'A[end_pos.lin][end_pos.col]'.
    while (!C.empty() && A[end_pos.lin][end_pos.col] == 0)
    {
        // "Extracting" the first element
        std::pair<long, long> cur_pos = C.front();
        // and afterwards, deleting the first element (i.e. the
        // just-"extracted" element, since we "extracted" it
        // and don't need it anymore).
        C.pop();

        // Here, we're checking for all (4, i.e. all 'nr_dirs') possible
        // directions, one by one, from N to V, clockwise.
        for (unsigned i = 0; i < nr_dirs; ++i)
        {
            // '.first' gives us the first element of the pair, the pair
            // variable being 'cur_pos' by default, and '.first'
            // giving us the line position of the matrix, by default.
            long new_line = cur_pos.first + dx[i];
            // '.second' gives us the second element of the pair, the pair
            // variable being 'cur_pos' by default, and '.second'
            // giving us the column position of the matrix, by default. 
            long new_col = cur_pos.second + dy[i];

            // if neighbour isn't a wall (or, more generally, if neighbour
            // isn't an invalid position in the matrix, the definition
            // of an invalid position depending on the problem).
            // AND
            // if neighbour is not visited (IN THE DEFAULT ALGORITHM, if a
            // neighbour is NOT visited (and JUST that, NOT that it ALSO is an
            // invalid position or ANYTHING ELSE) we have it NOTED/MARKED with 0).

            if (A[new_line][new_col] == 0)
            {
                // "mark" the neighbour as one (1) more than the current position,
                // i.e. give the neighbour a value higher by (exactly) one (1) than
                // the value of 'cur_pos' BECAUSE to get to ANY neighbour of the
                // position 'cur_pos', only ONE (additional) step is needed.
                A[new_line][new_col] = A[cur_pos.first][cur_pos.second] + 1;

                // push (i.e. insert/place) the pair onto the queue.
                C.push(std::make_pair(new_line, new_col));
            }
        }
    }
    // return the value of our end position; by default, the
    // algorithm should return the minimum number of steps one
    // has to perform to get from some position to another, which
    // is what we do in the default algorithm.
    return A[end_pos.lin][end_pos.col];
}
