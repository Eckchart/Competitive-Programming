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
ifstream cin("walle.in");
ofstream cout("walle.out");
#endif
#define cin ::cin
#define cout ::cout


int main()
{
    int N, M, T;
    cin >> N >> M >> T;
    vector<string> A(N);
    vector<pi> portals;
    pi ex, ent;
    for (int i = 0; i < N; ++i)
    {
        cin >> A[i];
        for (int j = 0; j < M; ++j)
        {
            if (A[i][j] == 'E')
            {
                ex = {i, j};
            }
            else if (A[i][j] == 'W')
            {
                ent = {i, j};
            }
            else if (A[i][j] == 'P')
            {
                portals.emplace_back(i, j);
            }
        }
    }
    const pi ds[] = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};
    const int INF = 1e9;
    // mdsnop - min dists no portal.
    vector<vector<int>> mdsnop[2];
    for (const int i : {0, 1})
    {
        mdsnop[i].resize(N, vector<int>(M, INF));
    }

    auto is_in_mat = [&](const int i, const int j) -> bool
    {
        return i >= 0 && i < N && j >= 0 && j < M;
    };
    
    auto bfsnop = [&](vector<vector<int>> &mdnop, const pi init_pos) -> void
    {
        // norm = normal (i.e. normal ('.') cells).
        // plus = plus (i.e. plus ('+') cells).
        enum { norm, plus };

        // Can't really do it with a deque cuz that acts like a stack rather than a queue
        // (though you could do it, if you *really* wanted, but it'd be much more tedious
        // than using 2 queues).
        queue<pi> poss[2];
        poss[norm].emplace(init_pos);
        mdnop[init_pos.first][init_pos.second] = 0;
        while (!(poss[norm].empty() && poss[plus].empty()))
        {
            int cur_x, cur_y;
            if (poss[norm].empty())
            {
                tie(cur_x, cur_y) = poss[plus].front();
                poss[plus].pop();
            }
            else if (poss[plus].empty())
            {
                tie(cur_x, cur_y) = poss[norm].front();
                poss[norm].pop();
            }
            else
            {
                // '<=' obvs. works too.
                if (mdnop[poss[norm].front().first][poss[norm].front().second] + 1 < mdnop[poss[plus].front().first][poss[plus].front().second] + T + 1)
                {
                    tie(cur_x, cur_y) = poss[norm].front();
                    poss[norm].pop();
                }
                else
                {
                    tie(cur_x, cur_y) = poss[plus].front();
                    poss[plus].pop();
                }
            }
            if (A[cur_x][cur_y] == 'P')
            {
                continue;
            }
            for (const pi &d : ds)
            {
                const int new_x = cur_x + d.first, new_y = cur_y + d.second;
                if (!is_in_mat(new_x, new_y) || A[new_x][new_y] == '#' || mdnop[new_x][new_y] != INF)
                {
                    continue;
                }
                mdnop[new_x][new_y] = mdnop[cur_x][cur_y] + T * (A[cur_x][cur_y] == '+') + 1;
                poss[A[new_x][new_y] == '+' ? plus : norm].emplace(new_x, new_y);
            }
        }
    };

    enum { from_ex, from_ent };
    bfsnop(mdsnop[from_ex], ex);
    bfsnop(mdsnop[from_ent], ent);
    // maxpex - max portal exit.
    // minpent - min portal entrance.
    int maxpex1{}, maxpex2{}, minpent(INF);
    pi coords_minpent, coords_maxpex1;
    for (const pi &portal : portals)
    {
        if (mdsnop[from_ent][portal.first][portal.second] < minpent)
        {
            minpent = mdsnop[from_ent][portal.first][portal.second];
            coords_minpent = portal;
        }
        if (mdsnop[from_ex][portal.first][portal.second] > maxpex1)
        {
            maxpex2 = maxpex1;
            maxpex1 = mdsnop[from_ex][portal.first][portal.second];
            coords_maxpex1 = portal;
        }
        else if (mdsnop[from_ex][portal.first][portal.second] > maxpex2)
        {
            maxpex2 = mdsnop[from_ex][portal.first][portal.second];
        }
    }
    int ans = mdsnop[from_ex][ent.first][ent.second];
    // W->P1->P2->E
    ans = min(ans, minpent + (coords_minpent == coords_maxpex1 ? maxpex2 : maxpex1));
    char chr = '?';
    for (const auto &d : ds)
    {
        const int new_x = coords_maxpex1.first + d.first, new_y = coords_maxpex1.second + d.second;
        if (!is_in_mat(new_x, new_y))
        {
            continue;
        }
        if (A[new_x][new_y] == '.')
        {
            chr = '.';
            break;
        }
        else if (A[new_x][new_y] == '+')
        {
            chr = '+';
        }
    }
    if (chr ^ '?')
    {
        // W->P1->P2->./+->P2->P3->E (P3 may be equal to (/the_same_as) P1!!! (and *NOT* only when there are 2 portals!! (consider below case e.g.)))
        /*
        3 7 5
        ...P...
        P..#+++
        E..PW++
        */
        ans = min(ans, minpent + 1 + T * (chr == '+') + 1 + maxpex2);
    }
    cout << (ans == INF ? -1 : ans);
}
