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

    int n;
    cin >> n;

    if (n < 6)
    {
        cout << "-1\n";
    }
    else
    {
        cout << "1 2\n1 3\n1 4\n";
        for (int cur_node = 5; cur_node <= n; ++cur_node)
        {
            cout << "2 " << cur_node << "\n";
        }
    }

    for (int cur_node = 2; cur_node <= n; ++cur_node)
    {
        cout << "1 " << cur_node << "\n";
    }
}
