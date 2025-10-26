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
ifstream cin("barlog.in");
ofstream cout("barlog.out");
#endif
#define cin ::cin
#define cout ::cout
int n, m, min_dist(2e9);
string magic_card;
vector<vector<string>> init_mat;
const pi ds[] = {{-1, 0}, {0, -1}, {1, 0}, {0, 1}};


inline bool is_in_mat(const int i, const int j)
{
    return i >= 0 && i < n && j >= 0 && j < m;
}


// checks if a is a subseq of b.
bool is_subseq(const string &a, const string &b)
{
    const int len1 = a.size(), len2 = b.size();
    int i{};
    for (int j = 0; j < len2 && i < len1; ++j)
    {
        i += a[i] == b[j];
    }
    return i == len1;
}


enum STATES
{
    IND_OPENED, VISITED, CLOSED, OPEN
};
vector<vector<STATES>> mat;


void bfs(const int i, const int j)
{
    queue<pi> poss;
    poss.push({i, j});
    mat[i][j] = VISITED;
    vector<vector<int>> min_cnt_rooms(n, vector<int>(m));
    min_cnt_rooms[i][j] = 1;
    while (!poss.empty())
    {
        int cur_i, cur_j;
        tie(cur_i, cur_j) = poss.front();
        poss.pop();
        const bool is_cur_subseq = is_subseq(init_mat[cur_i][cur_j], magic_card);
        // 1st condition *is* necessary, but, due to the fucking trash statement, this is not so obvious ;PPP
        if (is_cur_subseq && (cur_i == 0 || cur_i == n - 1 || cur_j == 0 || cur_j == m - 1))
        {
            min_dist = min(min_dist, min_cnt_rooms[cur_i][cur_j]);
        }
        for (const auto &d : ds)
        {
            const int new_i = cur_i + d.first, new_j = cur_j + d.second;
            if (!is_in_mat(new_i, new_j))
            {
                continue;
            }
            // 2nd condition *is* needed here, too, actually.
            if (is_cur_subseq && mat[new_i][new_j] != VISITED)
            {
                mat[new_i][new_j] = IND_OPENED;
            }
            if (mat[new_i][new_j] == VISITED || mat[new_i][new_j] == CLOSED)
            {
                continue;
            }
            min_cnt_rooms[new_i][new_j] = min_cnt_rooms[cur_i][cur_j] + 1;
            poss.push({new_i, new_j});
            mat[new_i][new_j] = VISITED;
        }
    }
}


int main()
{
    int c;
    cin >> c >> n >> m;
    init_mat.resize(n, vector<string>(m));
    for (auto &row : init_mat)
    {
        for (auto &str : row)
        {
            cin >> str;
        }
    }
    pi init_pos;
    cin >> init_pos.first >> init_pos.second >> magic_card;
    --init_pos.first, --init_pos.second;
    
    mat.resize(n, vector<STATES>(m, CLOSED));
        /* assert(is_subseq(init_mat[init_pos.first][init_pos.second], magic_card)); */
    mat[init_pos.first][init_pos.second] = OPEN;
    bfs(init_pos.first, init_pos.second);
    if (c == 1)
    {
        int ans{};
        for (int i = 0; i < n; ++i)
        {
            ans += count(begin(mat[i]), end(mat[i]), VISITED);
        }
        cout << ans;
    }
    else  // c == 2
    {
        cout << min_dist;
    }
}


// ID: #2894.
