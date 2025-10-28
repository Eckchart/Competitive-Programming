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


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    string S, T;
    cin >> S >> T;
    const int len_S = S.size(), len_T = T.size();
    
    int min_nr_diff = 2e9;
    for (int beg_of_substr = 0; beg_of_substr <= len_S - len_T; ++beg_of_substr)
    {
        int cur_nr_diff{};
        for (int idx_cur_substr = 0; idx_cur_substr < len_T; ++idx_cur_substr)
        {
            cur_nr_diff += T[idx_cur_substr] != S[beg_of_substr + idx_cur_substr];
        }
        min_nr_diff = min(min_nr_diff, cur_nr_diff);
    }
    
    cout << min_nr_diff;
}
