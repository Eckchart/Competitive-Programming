#include <iostream>
#include <fstream>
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
using pld = pair<LD, LD>;


int get_nr_bin_digs(ULL nr)
{
    int digs = 0;
    for (; nr; ++digs, nr /= 2)
        ;
    return digs;
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    ULL n, m;
    int i;
    cin >> n >> m >> i;

    bitset<64> bin_n(n), bin_m(m);
    for (int m_pos = 0, nr_bin_digs_m = get_nr_bin_digs(m); m_pos < nr_bin_digs_m && i < 64; ++m_pos, ++i)
    {
        bin_n[i] = bin_m[m_pos];
    }

    cout << bin_n.to_ullong();
}


// ID: #2735.
