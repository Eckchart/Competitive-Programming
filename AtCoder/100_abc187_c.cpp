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
    ios::sync_with_stdio(0);
    cin.tie(0);

    int N;
    cin >> N;

    unordered_map<string, int> occ[2];
    for (int i = 0; i < 2; ++i)
    {
        occ[i].reserve(4 * N);
        occ[i].max_load_factor(0.25);
    }
    string sol;
    while (N--)
    {
        string str;
        cin >> str;

        if (!sol.empty())
        {
            continue;
        }
        if (str.front() == '!')
        {
            if (occ[0][str.substr(1)])
            {
                sol = str.substr(1);
            }
            ++occ[1][str];
        }
        else
        {
            if (occ[1]["!" + str])
            {
                sol = str;
            }
            ++occ[0][str];
        }
    }

    if (sol.empty())
    {
        cout << "satisfiable";
    }
    else
    {
        cout << sol;
    }
}


// You just have to see if there exists *at least* a string 'str' such that there also
// exists *at least* a string '"!" + "str"' (i.e. '!' concatenated with 'str'), and if it
// does, print 'str', but the problem statement is a bit ambiguous on this...
