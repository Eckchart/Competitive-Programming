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


int main()
{
    ifstream cin("repetare.in");
    ofstream cout("repetare.out");

    int n;
    cin >> n;
    
    unordered_map<int, int> occ;
    occ.reserve(4 * n);
    occ.max_load_factor(0.25);
    vector<int> nrs1(n);
    for (int &nr : nrs1)
    {
        cin >> nr;

        ++occ[nr];
    }

    int m;
    cin >> m;

    bool impossible{false};
    vector<int> nrs2(m);
    for (int &nr : nrs2)
    {
        cin >> nr;

        impossible |= occ.count(nr) == 0;
    }
    if (impossible)
    {
        cout << "IMPOSIBIL";
        return 0;
    }

    int i{}, nr_rep{1};
    for (int j = 0; ; nr_rep += i == n - 1, i = (i + 1) % n)
    {
        for (; nrs1[i] != nrs2[j]; nr_rep += i == n - 1, i = (i + 1) % n)
            ;
        if (++j == m)
        {
            break;
        }
    }

    cout << nr_rep;
}
