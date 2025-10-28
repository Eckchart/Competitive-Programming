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
#else
ifstream cin("immortal.in");
ofstream cout("immortal.out");
#endif
#define cin ::cin
#define cout ::cout
const int MAX_N = 20, MAX_M = 20, MAX_I = 15;
int N, M, I;
bitset<MAX_M> mat[MAX_N];
array<pi, MAX_I> ims;


void back()
{
    static const int MAX_NR_MOVES = 14;
    static array<pair<pi, pi>, MAX_NR_MOVES> cur_moves;
    static int last_idx_cur_moves{-1};
    if (last_idx_cur_moves + 1 == I - 1)
    {
        for (int i = 0; i <= last_idx_cur_moves; ++i)
        {
            auto &move = cur_moves[i];
            cout << ++move.first.first << " " << ++move.first.second << " " << ++move.second.first << " " << ++move.second.second << "\n";
        }
        exit(0);
    }
    for (int i = 0; i < I; ++i)
    {
        pi &im = ims[i];
        if (mat[im.first][im.second] ^ 1)
        {
            continue;
        }
        static const array<pi, 4> deltas = {{{-1, 0}, {1, 0}, {0, -1}, {0, 1}}};
        for (const auto &delta : deltas)
        {
            const int dx = delta.first, dy = delta.second;
            if (im.first + dx < 0 || im.first + dx >= N || im.second + dy < 0 || im.second + dy >= M || mat[im.first + dx][im.second + dy] ^ 1)
            {
                continue;
            }
            const pi new_pos = {im.first + 2 * dx, im.second + 2 * dy};
            if (new_pos.first < 0 || new_pos.first >= N || new_pos.second < 0 || new_pos.second >= M || mat[new_pos.first][new_pos.second])
            {
                continue;
            }
            cur_moves[++last_idx_cur_moves] = {{im.first, im.second}, {new_pos.first, new_pos.second}};
            const auto aux = im;
            mat[im.first][im.second].flip();
            mat[im.first + dx][im.second + dy].flip();
            mat[new_pos.first][new_pos.second].flip();
            im = new_pos;
            back();
            im = aux;
            mat[new_pos.first][new_pos.second].flip();
            mat[im.first + dx][im.second + dy].flip();
            mat[im.first][im.second].flip();
            --last_idx_cur_moves;
        }
    }
}


int main()
{
    cin >> N >> M >> I;
    for (int q = 0; q < I; ++q)
    {
        int x, y;
        cin >> x >> y;
        --x, --y;
        mat[x][y] = 1;
        ims[q] = {x, y};
    }
    back();
}
