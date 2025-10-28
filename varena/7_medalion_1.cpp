#include <fstream>
#include <algorithm>
#include <vector>
using namespace std;
typedef long long LL;
LL k, n, p;
int cur_line, cur_col;
int pos[301][301];
bool do_exit = false;
vector<int> line_sum;


inline LL my_mod(LL a, const LL &m)
{
    a %= m;
    if (a < 0)
    {
        a += m;
    }
    return a;
}


void build_matrix()
{
    static int right = 1, down = 1, left = 2, up = 2;
    static int cur_step = 0;

    // Go right (column).
    for (int cnt = 0; cnt < right; ++cnt, ++cur_col)
    {
        pos[cur_line][cur_col] = ++cur_step;
        line_sum[cur_line] += my_mod(cur_step - 1, k) + 1;
    }
    if (cur_line == 0)
    {
        do_exit = true;
        return;
    }

    // Go down (line).
    for (int cnt = 0; cnt < down; ++cnt, ++cur_line)
    {
        pos[cur_line][cur_col] = ++cur_step;
        line_sum[cur_line] += my_mod(cur_step - 1, k) + 1;
    }

    // Go left (column).
    for (int cnt = 0; cnt < left; ++cnt, --cur_col)
    {
        pos[cur_line][cur_col] = ++cur_step;
        line_sum[cur_line] += my_mod(cur_step - 1, k) + 1;
    }

    // Go up (line).
    for (int cnt = 0; cnt < up; ++cnt, --cur_line)
    {
        pos[cur_line][cur_col] = ++cur_step;
        line_sum[cur_line] += my_mod(cur_step - 1, k) + 1;
    }

    // Update!
    if (cur_line == 0)
    {
        ++right;
    }
    else
    {
        right += 2;
    }
    for (int* dir : {&down, &left, &up})
    {
        *dir += 2;
    }
}


int main()
{
    ifstream fin("medalion.in");

    fin >> k >> n >> p;
    cur_line = cur_col = n / 2;
    line_sum.resize(n);

    while (!do_exit)
    {
        build_matrix();
    }
    pos[0][n - 1] = n * n;

    ofstream fout("medalion.out");

    fout << *max_element(begin(line_sum), end(line_sum)) << "\n";
    fout << my_mod((2 * p + 1) * (2 * p + 1) - (p + 1), k) + 1;
}


// done
