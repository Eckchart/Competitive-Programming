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
const int MAX_N = 1e6;
vector<int> nr_divs(MAX_N, 1);


void set_nr_divs()
{
    for (int i = 2; i <= MAX_N; ++i)
    {
        for (int j = i; j <= MAX_N; j += i)
        {
            ++nr_divs[j];
        }
    }
}


int main()
{
    set_nr_divs();
    
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int N;
    cin >> N;

    int res = 0;
    for (int C = 1; C < N; ++C)
    {
        res += nr_divs[N - C];
    }

    cout << res;
}
