#include <iostream>
#include <fstream>
#include <cstdio>
#include <string>
#include <stack>
#include <queue>
#include <random>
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
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using pdd = pair<double, double>;
using pld = pair<ld, ld>;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int N;
    cin >> N;

    vector<int> nrs(N);
    for (int &nr : nrs)
    {
        cin >> nr;
    }

    ll max_in_seq_pref = 0, cur_in_seq_pref = 0, tot_seqs_pref = 0, res = 0;
    for (const int nr : nrs)
    {
        max_in_seq_pref = max(max_in_seq_pref, cur_in_seq_pref += nr);
        res = max(res, max_in_seq_pref + tot_seqs_pref);
        tot_seqs_pref += cur_in_seq_pref;
    }

    cout << res;
}
