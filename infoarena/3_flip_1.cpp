#include <algorithm>
#include <fstream>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
const int MAX_DIM = 16;
int N, M;
int max_sum;
// flipped[q] = -1 *if flipped* (changed the sign of all numbers on
// line 'q'), else 1 (changed nothing, numbers on line 'q' are as they
// were given in the input).
int A[MAX_DIM][MAX_DIM], flipped[MAX_DIM];


int get_sum()
{
    int res = 0;
    for (int col = 0; col < M; ++col)
    {
        int sum_cur_col = 0;
        for (int line = 0; line < N; ++line)
        {
            sum_cur_col += A[line][col] * flipped[line];
        }

        // If the sum of the current column (i.e. of column 'col') is negative,
        // then we just consider that we inverted the column (flipped it), thus
        // making the sum of the column positive, since we want the highest possible
        // total sum (global maximum), and we're obviously not going to get the
        // highest possible sum, if, for some column, we did not flip it, whereas
        // if we flipped it we would/could have got a higher value. The flipping
        // per se can be beautifully done with the use of the abs() function (not
        // hard to see how that works); what we *actually* iterate over and flip
        // are the lines, it is not too hard to see that we couldn't do this same
        // abs() trick for both the lines and the columns at the same time!
        res += abs(sum_cur_col);
    }

    return res;
}


void solve(const int &cur_line)
{
    if (cur_line == N)
    {
        max_sum = max(max_sum, get_sum());
        return;
    }

    //////////////////////////////////////
    // Flip current line.
    flipped[cur_line] = 1;
    solve(cur_line + 1);
    flipped[cur_line] = -1;
    //////////////////////////////////////

    // Don't flip current line.
    solve(cur_line + 1);
}


int main()
{
    ifstream cin("flip.in");
    ofstream cout("flip.out");

    cin >> N >> M;

    for (int i = 0; i < N; ++i)
    {
        for (int j = 0; j < M; ++j)
        {
            cin >> A[i][j];
        }
    }

    solve(0);

    cout << max_sum;
}
