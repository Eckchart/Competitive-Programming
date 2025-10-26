#include <bits/stdc++.h>
#include <cassert>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pl = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;
using big_nr = int[1500];
int subtask, N, K, P;
ifstream fin("nkgraf.in");
ofstream fout("nkgraf.out");


void solve(const int idx_arc)
{
    static bool found_sol{false};
    static int idx_cur_graph{};
    static set<pi> cur_digraph;

    if (idx_arc == K)
    {
        if (++idx_cur_graph == P)
        {
            for (const pi &arc : cur_digraph)
            {
                fout << arc.first << " " << arc.second << "\n";
            }
            found_sol = true;
        }
        return;
    }

    for (int node1 = 1; node1 <= N && !found_sol; ++node1)
    {
        for (int node2 = 1; node2 <= N && !found_sol; ++node2)
        {
            if (node2 == node1 || cur_digraph.count({node1, node2}))
            {
                continue;
            }
            if (!cur_digraph.empty() && make_pair(node1, node2) < *prev(end(cur_digraph)))
            {
                continue;
            }

            cur_digraph.emplace(node1, node2);
            solve(idx_arc + 1);
            cur_digraph.erase(prev(end(cur_digraph)));
        }
    }
}


void multiply(big_nr &x, const int y)
{
    int t = 0;
    for (int i = 1; i <= x[0]; ++i, t /= 10)
    {
        t += x[i] * y;
        x[i] = t % 10;
    }
    while (t != 0)
    {
        x[++x[0]] = t % 10;
        t /= 10;
    }
}


int divide(big_nr &x, const int n)
{
    int r = 0;
    for (int i = x[0]; i >= 1; --i)
    {
        r = 10 * r + x[i];
        x[i] = r / n;
        r %= n;
    }
    for (; x[x[0]] == 0 && x[0] > 1; --x[0]);
    return r;
}


void print_big_comb(const int N, const int K)
{
    big_nr res{1, 1};
    for (int i = N; i > N - K; --i)
    {
        multiply(res, i);
    }
    for (int i = 1; i <= K; ++i)
    {
            /* assert(divide(res, i) == 0); */
        divide(res, i);
    }

    for (int i = res[0]; i >= 1; --i)
    {
        fout << res[i];
    }
}


int main()
{
    fin >> subtask >> N >> K >> P;

    switch (subtask)
    {
    case 1:
        print_big_comb(N * (N - 1), K);

        break;
    
    default:  // subtask = 2
        solve(0);
    }
}
