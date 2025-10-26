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

    if (n % 2 == 0)
    {
        cout << "NO";
        return 0;
    }

    vector<int> res(2 * n);
    int sign = -1, cur_val = 2 * n;
    for (int i = 0; i < n; ++i, sign *= -1)
    {
        res[i] = cur_val, res[i + n] = cur_val + sign;
        cur_val -= sign == -1 ? 3 : 1;
    }

    cout << "YES\n";
    for (const int &nr : res)
    {
        cout << nr << " ";
    }
}
