#include "bits/stdc++.h"
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pll = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;
// #define LOCAL
#ifdef LOCAL
ifstream cin("input.txt");
ofstream cout("output2.txt");
#endif
#define cin ::cin
#define cout ::cout
int n, m;
vector<bool> col_ff, line_ff;
vector<pi> monsters;
bool found_sol;


inline bool is_in_mat(const int l, const int c)
{
    return l >= 0 && l < n && c >= 0 && c < m;
}


bool can_exit(const pi &monster, const vector<string> &mat)
{
    vector<vector<bool>> was_enq(n, vector<bool>(m));
    queue<pi> nodes;
    nodes.emplace(monster);
    was_enq[monster.first][monster.second] = true;
    bool found_exit{false};
    while (!nodes.empty())
    {
        const pi cur_pos = nodes.front();
        nodes.pop();
        if (cur_pos.first == 0 || cur_pos.first == n - 1 || cur_pos.second == 0 || cur_pos.second == m - 1)
        {
            found_exit = true;
            break;
        }
        static const pi ds[] = {{-1, 0}, {0, -1}, {0, 1}, {1, 0}};
        for (const pi &d : ds)
        {
            const int new_x = cur_pos.first + d.first, new_y = cur_pos.second + d.second;
            if (!is_in_mat(new_x, new_y) || mat[new_x][new_y] == '#' || was_enq[new_x][new_y] || line_ff[new_x] || col_ff[new_y])
            {
                continue;
            }
            was_enq[new_x][new_y] = true;
            nodes.push({new_x, new_y});
        }
    }
    return found_exit;
}


class CageTheMonster
{
public:
    int capture(const vector<string> &labyrinth)
    {
        line_ff.resize(n = labyrinth.size());
        col_ff.resize(m = labyrinth.front().size());
        for (int i = 0; i < n; ++i)
        {
            for (int j = 0; j < m; ++j)
            {
                if (labyrinth[i][j] == '^')
                {
                    monsters.emplace_back(i, j);
                }
            }
        }
        int res{5};
        // (indexing from right to left) 0 - left, 1 - right, 2 - up, 3 - down.
        for (const pi &monster : monsters)
        {
            for (int i = 0; i < (1 << 4); ++i)
            {
                // if .second == 0: line;
                // if .second == 1: col.
                vector<pair<int, bool>> ffs;
                if ((i & 1) && monster.second - 1 >= 0)
                {
                    col_ff[monster.second - 1] = true;
                    ffs.emplace_back(monster.second - 1, 1);
                }
                if (((i >> 1) & 1) && monster.second + 1 < m)
                {
                    col_ff[monster.second + 1] = true;
                    ffs.emplace_back(monster.second + 1, 1);
                }
                if (((i >> 2) & 1) && monster.first - 1 >= 0)
                {
                    line_ff[monster.first - 1] = true;
                    ffs.emplace_back(monster.first - 1, 0);
                }
                if (((i >> 3) & 1) && monster.first + 1 < n)
                {
                    line_ff[monster.first + 1] = true;
                    ffs.emplace_back(monster.first + 1, 0);
                }
                if (!can_exit(monster, labyrinth) && ffs.size() < res)
                {
                    res = ffs.size();
                }
                for (const auto &ff : ffs)
                {
                    auto &cont = ff.second ? col_ff : line_ff;
                    cont[ff.first] = false;
                }
            }
        }
        return res == 5 ? -1 : res;
    }
} q;


// Key observations(2): maximum answer is 4 AND you should place the force fields only immediately
// to the left, right, above, below the current monster ;)
// Note: probably faster with dfs, or smtHn..
