#include "bits/stdc++.h"
#include <cassert>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pll = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;


int main()
{
    ifstream cin("cetate.in");
    ofstream cout("cetate.out");

    int c, N, M, K;
    cin >> c >> N >> M >> K;

    vector<vector<int>> mat(N + 1, vector<int>(M + 1));
    for (int i = 1; i <= N; ++i)
    {
        for (int j = 1; j <= M; ++j)
        {
            cin >> mat[i][j];
        }
    }

    vector<vector<ll>> pref2d(N + 1, vector<ll>(M + 1));
    for (int i = 1; i <= N; ++i)
    {
        for (int j = 1; j <= M; ++j)
        {
            pref2d[i][j] = mat[i][j] + pref2d[i - 1][j] + pref2d[i][j - 1] - pref2d[i - 1][j - 1];
        }
    }

    auto get_submatrix_sum = [&](const int x1, const int y1, const int x2, const int y2) -> ll
    {
        assert(1 <= x1 && x1 <= x2);
        assert(1 <= y1 && y1 <= y2);
        return pref2d[x2][y2] - pref2d[x2][y1 - 1] - pref2d[x1 - 1][y2] + pref2d[x1 - 1][y1 - 1];
    };

    auto solve = [&](const int line1, const int line2) -> pair<ll, pi>
    {
        vector<ll> pref(M + 1);
        for (int col = 1; col <= M; ++col)
        {
            pref[col] = pref[col - 1] + get_submatrix_sum(line1, col, line2, col);
        }

        // This has elements of type {prefix sum value, column position}.
        deque<pair<ll, int>> last_K_nrs;

        auto get_min = [&last_K_nrs]() -> pair<ll, int>
        {
            return last_K_nrs.front();
        };

        auto add_elem = [&last_K_nrs](const ll elem_to_add, const int idx_elem) -> void
        {
            while (!last_K_nrs.empty() && elem_to_add <= last_K_nrs.back().first)
            {
                last_K_nrs.pop_back();
            }
            last_K_nrs.emplace_back(elem_to_add, idx_elem);
        };

        /**
         * @param idx: the index we are at, *while reading the input*, when removing/deleting the
         * front (front, since this is a modified *queue*, but nonetheless still a *queue*) element,
         * i.e. the K-th last element we inserted, since we need just the last K elements in our queue.
         */
        auto del_elem = [&last_K_nrs, &K](const int idx) -> void
        {
            if (!last_K_nrs.empty() && last_K_nrs.front().second == idx - K)
            {
                last_K_nrs.pop_front();
            }
        };

        // We begin with {sum, index} -> (0, 0) in case the maximum-cost contiguous subsequence of length at most
        // K begins at column 1 (i.e., is exactly a prefix of the columns (delimited by the current 2 lines)).
        add_elem(0, 0);
        pair<ll, pi> res;
        res.first = -1e18;
        for (int col = 1; col <= M; ++col)
        {
            if (pref[col] - get_min().first > res.first)
            {
                res = {pref[col] - get_min().first, {get_min().second + 1, col}};
            }
            add_elem(pref[col], col);
            del_elem(col);
        }

        return res;
    };

    pair<ll, array<int, 4>> res;
    res.first = -1e18;
    if (c == 1)
    {
        for (int i = 1; i + K - 1 <= N; ++i)
        {
            for (int j = 1; j + K - 1 <= M; ++j)
            {
                const ll cur_res = get_submatrix_sum(i, j, i + K - 1, j + K - 1);

                if (cur_res > res.first)
                {
                    res = {cur_res, {i, j, i + K - 1, j + K - 1}};
                }
            }
        }
    }
    else
    {
        for (int i1 = 1; i1 <= N; ++i1)
        {
            for (int i2 = i1; i2 <= N && i2 - i1 + 1 <= K; ++i2)
            {
                const auto cand_res = solve(i1, i2);
                // 'cand_submatrix' - coordinates of the candidate result's submatrix.
                const auto cand_submatrix = {i1, cand_res.second.first, i2, cand_res.second.second};

                if (cand_res.first > res.first
                    || (cand_res.first == res.first && lexicographical_compare(begin(cand_submatrix), end(cand_submatrix), begin(res.second), end(res.second))))
                {
                    res = {cand_res.first, {i1, cand_res.second.first, i2, cand_res.second.second}};
                }
            }
        }
    }

    cout << res.first << "\n";
    for (const int coords : res.second)
    {
        cout << coords << " ";
    }
}


// To solve this problem, you have to solve the following subproblem:
// Given an array 'a', find the (contiguous) subsequence with the maximum sum having
// length at *most* K, in O(N), N = length of array 'a'. The editorial for this problem
// explains how to do this, but I don't fully understand it, and I can't find anything about
// it online (at least, not very easily) either.,,.
// IMPORTANT NOTE: For 2nd subtask of this whole problem, and for the subproblem described above, just see:
// https://cp-algorithms.com/data_structures/stack_queue_modification.html (I also successfully used this technique,
// specifically, the application at the end of the article using that queue modification, in problem 'Zen' (#1930),
// also on pbinfo.).
// Note2 (not as important, I suppose): The official solution (at least, the one on pbinfo) seems to solve the 2nd
// subtask in exactly the same way, using the queue modification thing... Only, it is a little faster overall because
// it uses only C arrays, and is more C-like ig, etc. etc..
// Note3: Also see https://infoarena.ro/problema/deque, wherein this trick with the deque is used, as well as other
// problems that can be solved with the trick, and yet other stuff related to the deque DS.
