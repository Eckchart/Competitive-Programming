#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pl = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;
using move_funcs_T = void (*)(pi &cur_coords, const vector<vector<int>> &mat);
const int MAX_NR = 25e4;
int N;
pi start_point;
char move_dir;
bitset<MAX_NR + 1> was_output;
vector<move_funcs_T> move_funcs;

ifstream fin("ghem.in");
ofstream fout("ghem.out");


enum MOVES
{
    RIGHT, DOWN, LEFT, UP
};


inline bool is_in_mat(const pi &coord)
{
    return 0 <= coord.first && coord.first < N && 0 <= coord.second && coord.second < N;
}


void move_right(pi &cur_coords, const vector<vector<int>> &mat)
{
    ++cur_coords.second;
    while (is_in_mat(cur_coords) && !was_output[mat[cur_coords.first][cur_coords.second]])
    {
        fout << mat[cur_coords.first][cur_coords.second] << " ";
        was_output[mat[cur_coords.first][cur_coords.second]] = true;

        ++cur_coords.second;
    }
    --cur_coords.second;
}


void move_down(pi &cur_coords, const vector<vector<int>> &mat)
{
    ++cur_coords.first;
    while (is_in_mat(cur_coords) && !was_output[mat[cur_coords.first][cur_coords.second]])
    {
        fout << mat[cur_coords.first][cur_coords.second] << " ";
        was_output[mat[cur_coords.first][cur_coords.second]] = true;

        ++cur_coords.first;
    }
    --cur_coords.first;
}


void move_left(pi &cur_coords, const vector<vector<int>> &mat)
{
    --cur_coords.second;
    while (is_in_mat(cur_coords) && !was_output[mat[cur_coords.first][cur_coords.second]])
    {
        fout << mat[cur_coords.first][cur_coords.second] << " ";
        was_output[mat[cur_coords.first][cur_coords.second]] = true;

        --cur_coords.second;
    }
    ++cur_coords.second;
}


void move_up(pi &cur_coords, const vector<vector<int>> &mat)
{
    --cur_coords.first;
    while (is_in_mat(cur_coords) && !was_output[mat[cur_coords.first][cur_coords.second]])
    {
        fout << mat[cur_coords.first][cur_coords.second] << " ";
        was_output[mat[cur_coords.first][cur_coords.second]] = true;

        --cur_coords.first;
    }
    ++cur_coords.first;
}


void solve(pi &start_point, const vector<MOVES> &move_seq, const vector<vector<int>> &mat)
{
    fout << mat[start_point.first][start_point.second] << " ";
    was_output[mat[start_point.first][start_point.second]] = true;

    while (was_output.count() != N * N)
    {
        for (const MOVES &cur_move : move_seq)
        {
            move_funcs[cur_move](start_point, mat);
        }
    }
}


int main()
{
    move_funcs = {move_right, move_down, move_left, move_up};

    fin >> N >> start_point.first >> start_point.second >> move_dir;
    --start_point.first, --start_point.second;

    // move_seqs[0] -> moves for 'vertical' start;
    // move_seqs[1] -> moves for 'horizontal' start.
    map<pi, vector<MOVES>> move_seqs[2];
    move_seqs[0].insert({{0, 0}, {DOWN, RIGHT, UP, LEFT}});
    move_seqs[0].insert({{0, N - 1}, {DOWN, LEFT, UP, RIGHT}});
    move_seqs[0].insert({{N - 1, 0}, {UP, RIGHT, DOWN, LEFT}});
    move_seqs[0].insert({{N - 1, N - 1}, {UP, LEFT, DOWN, RIGHT}});
    move_seqs[1].insert({{0, 0}, {RIGHT, DOWN, LEFT, UP}});
    move_seqs[1].insert({{0, N - 1}, {LEFT, DOWN, RIGHT, UP}});
    move_seqs[1].insert({{N - 1, 0}, {RIGHT, UP, LEFT, DOWN}});
    move_seqs[1].insert({{N - 1, N - 1}, {LEFT, UP, RIGHT, DOWN}});
    vector<vector<int>> mat(N, vector<int>(N));
    for (int i = 0; i < N; ++i)
    {
        iota(begin(mat[i]), end(mat[i]), N * i + 1);
    }

    solve(start_point, move_seqs[move_dir & 1][start_point], mat);
}
