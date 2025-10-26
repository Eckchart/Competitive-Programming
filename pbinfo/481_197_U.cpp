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
int n, k;

ifstream fin("combinari.in");
ofstream fout("combinari.out");


void back(const int i, const int n, const int k)
{
    static vector<int> cur_comb;

    if (k == 0)
    {
        for (const int nr : cur_comb)
        {
            fout << nr << " ";
        }
        fout << "\n";
        
        return;
    }

    for (int j = i; j <= n; ++j)
    {
        cur_comb.emplace_back(j);
        back(j + 1, n, k - 1);
        cur_comb.pop_back();
    }
}


int main()
{
    fin >> n >> k;

    back(1, n, k);
}
