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
const int SUFFICIENTLY_BIG_NR = 23;
mt19937_64 rng(chrono::high_resolution_clock::now().time_since_epoch().count());


void dfs(const int nr, const string &cur_seq, const int len_seq)
{
    if (nr == 0)
    {
        cout << cur_seq;
        exit(0);
    }
    if (len_seq == SUFFICIENTLY_BIG_NR)
    {
        return;
    }

    static char arr[] = {'-', '+'};
    shuffle(begin(arr), end(arr), rng);
    
    dfs(nr + (44 - arr[0]) * (len_seq + 1) * (len_seq + 1), cur_seq + arr[1], len_seq + 1);
    dfs(nr + (44 - arr[1]) * (len_seq + 1) * (len_seq + 1), cur_seq + arr[0], len_seq + 1);
}


int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int n;
    cin >> n;

    dfs(n, "", 0);
}
