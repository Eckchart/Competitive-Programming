#include "bits/stdc++.h"
#include <cassert>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pl = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;
const int MAX_N = 1e6, MAX_M = MAX_N;
char cur_digs[MAX_M + 1], seq[MAX_N];


int main()
{
    ifstream cin("trompeta.in");
    ofstream cout("trompeta.out");

    int N, M;
    cin >> N >> M >> seq;

    int last_idx_in_stack{-1};
    for (int i{}; i < N; ++i)
    {
        const auto dig = seq[i];
        
        while (~last_idx_in_stack && dig > cur_digs[last_idx_in_stack] && N - i + last_idx_in_stack >= M)
        {
            --last_idx_in_stack;
        }
        if (last_idx_in_stack + 1 < M)
        {
            cur_digs[++last_idx_in_stack] = dig;
        }
    }

    int idx{};
    for ( ; idx <= last_idx_in_stack && cur_digs[idx] == '0'; ++idx)
        ;
    if (idx == last_idx_in_stack + 1)
    {
        cout << "0";
        return 0;
    }
    cur_digs[++last_idx_in_stack] = '\0';
    cout << cur_digs + idx;
}
