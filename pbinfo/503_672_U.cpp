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
ifstream cin("postordine.in");
ofstream cout("postordine.out");
vector<array<int, 3>> adj;


void postord(const int node)
{
    if (node)
    {
        postord(adj[node][1]);
        postord(adj[node][2]);
        ::cout << adj[node][0] << " ";
    }
}


int main()
{
    int n;
    ::cin >> n;

    int root;
    // XOR sum (from 1 to n).
    if (n % 4 == 0)
    {
        root = n;
    }
    else if (n % 4 == 1)
    {
        root = 1;
    }
    else if (n % 4 == 2)
    {
        root = n + 1;
    }
    else  // n % 4 = 3.
    {
        root = 0;
    }

    adj.resize(n + 1);
    for (int i = 1; i <= n; ++i)
    {
        int X, st, dr;
        ::cin >> X >> st >> dr;

        root ^= st ^ dr;
        adj[i] = {X, st, dr};
    }

    postord(root);
}
