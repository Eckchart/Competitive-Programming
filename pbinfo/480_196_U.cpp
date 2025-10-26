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

ifstream fin("aranjamente.in");
ofstream fout("aranjamente.out");


void back(const int n, const int k)
{
    static vector<int> cur_arrangement;

    if (k == 0)
    {
        for (const int nr : cur_arrangement)
        {
            fout << nr << " ";
        }
        fout << "\n";

        return;
    }

    for (int nr = 1; nr <= n; ++nr)
    {
        if (count(begin(cur_arrangement), end(cur_arrangement), nr))
        {
            continue;
        }

        cur_arrangement.emplace_back(nr);
        back(n, k - 1);
        cur_arrangement.pop_back();
    }
}


int main()
{
    fin >> n >> k;

    back(n, k);
}
