#include <iostream>
#include <fstream>
#include <cstdio>
#include <string>
#include <stack>
#include <queue>
#include <random>
#include <deque>
#include <cassert>
#include <set>
#include <map>
#include <unordered_set>
#include <unordered_map>
#include <numeric>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <vector>
#include <list>
#include <forward_list>
#include <array>
#include <cstring>
#include <cmath>
#include <tuple>
#include <complex>
#include <bitset>
#include <climits>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using pdd = pair<double, double>;
using pld = pair<ld, ld>;
using my_funcs_type = void (*)(const pii &top_left, const vector<pii> &one_poss);
char s[105][105];
vector<vector<pii>> res;


void solve3(const pii &top_left, const vector<pii> &one_poss)
{
    const vector<pii> &op(one_poss);
    for (const auto &pos : op)
    {
        s[pos.first][pos.second] = '0';
    }
    res.emplace_back(one_poss);
}


void solve2(const pii &top_left, const vector<pii> &one_poss)
{
    vector<pii> op{one_poss.front()};
    for (int i = top_left.first; i <= top_left.first + 1; ++i)
    {
        for (int j = top_left.second; j <= top_left.second + 1; ++j)
        {
            if (s[i][j] == '0')
            {
                op.push_back({i, j});
                s[i][j] = '1';
            }
        }
    }
    s[one_poss.front().first][one_poss.front().second] = '0';
    res.emplace_back(op);

    vector<pii> new_one_poss;
    for (int i = top_left.first; i <= top_left.first + 1; ++i)
    {
        for (int j = top_left.second; j <= top_left.second + 1; ++j)
        {
            if (s[i][j] == '1')
            {
                new_one_poss.push_back({i, j});
            }
        }
    }

    solve3(top_left, new_one_poss);
}


void solve1(const pii &top_left, const vector<pii> &one_poss)
{
    vector<pii> op{one_poss.front()};
    for (int i = top_left.first; i <= top_left.first + 1 && op.size() < 3; ++i)
    {
        for (int j = top_left.second; j <= top_left.second + 1 && op.size() < 3; ++j)
        {
            if (s[i][j] == '0')
            {
                op.push_back({i, j});
                s[i][j] = '1';
            }
        }
    }
    s[one_poss.front().first][one_poss.front().second] = '0';
    res.emplace_back(op);
    
    vector<pii> new_one_poss;
    for (int i = top_left.first; i <= top_left.first + 1; ++i)
    {
        for (int j = top_left.second; j <= top_left.second + 1; ++j)
        {
            if (s[i][j] == '1')
            {
                new_one_poss.push_back({i, j});
            }
        }
    }

    solve2(top_left, new_one_poss);
}


void solve4(const pii &top_left, const vector<pii> &one_poss)
{
    vector<pii> op(begin(one_poss), begin(one_poss) + 3);
    for (const auto &pos : op)
    {
        s[pos.first][pos.second] = '0';
    }
    res.emplace_back(op);

    vector<pii> new_one_poss{one_poss.back()};
    solve1(top_left, new_one_poss);
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int t;
    cin >> t;

    while (t--)
    {
        static const vector<my_funcs_type> funcs{solve1, solve2, solve3, solve4};
        
        int n, m;
        cin >> n >> m;

        for (int i = 1; i <= n; ++i)
        {
            cin >> (s[i] + 1);
        }

        for (int i = 1; i <= n - 1; ++i)
        {
            for (int j = 1; j <= m - 1; ++j)
            {
                const pii top_left{i, j};
                vector<pii> one_poss;
                int nr_zeroes = 0;
                for (int p = top_left.first; p <= top_left.first + 1; ++p)
                {
                    for (int q = top_left.second; q <= top_left.second + 1; ++q)
                    {
                        if (s[p][q] == '1')
                        {
                            ++nr_zeroes;
                            one_poss.push_back({p, q});
                        }
                    }
                }

                if (nr_zeroes)
                {
                    funcs[nr_zeroes - 1](top_left, one_poss);
                }
            }
        }

        cout << res.size() << "\n";
        for (const auto &op : res)
        {
            for (const pii &pos : op)
            {
                cout << pos.first << " " << pos.second << " ";
            }
            cout << "\n";
        }

        res.clear();
    }
}
