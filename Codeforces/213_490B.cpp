#include <iostream>
#include <cstdio>
#include <string>
#include <stack>
#include <queue>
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
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
const int MAX_NR = 1e6;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int n;
    cin >> n;
    vector<int> res(n + 1), after(MAX_NR + 1), before(MAX_NR + 1);
    bitset<MAX_NR + 1> occ;
    vector<pii> ppl;
    for (int i = 0; i < n; ++i)
    {
        static pii pers;
        cin >> pers.first >> pers.second;

        ppl.emplace_back(pers);
        after[pers.first] = pers.second;
        before[pers.second] = pers.first;
        occ[pers.first].flip();
        occ[pers.second].flip();
    }

    int first_nr;
    for (const pii &person : ppl)
    {
        if (occ[person.first])
        {
            first_nr = person.first;
            break;
        }
    }
    for (int odd_nr = first_nr, even_nr = after[0], cur_idx = 1;
         odd_nr || even_nr;
         odd_nr = !!odd_nr * after[odd_nr], even_nr = !!even_nr * after[even_nr], cur_idx += 2)
    {
        res[!!odd_nr * cur_idx] = odd_nr;
        res[!!even_nr * (cur_idx + 1)] = even_nr;
    }

    for (int i = 1; i <= n; ++i)
    {
        cout << res[i] << " ";
    }
}
