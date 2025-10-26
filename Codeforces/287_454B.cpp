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

    int n;
    cin >> n;

    vector<int> nrs(n);
    for (int &nr : nrs)
    {
        cin >> nr;
    }

    bool found_sep = false;
    int sep_pos = n - 1;
    for (int i = 0; i < n; ++i)
    {
        if (nrs[i] > nrs[(i + 1) % n])
        {
            if (found_sep)
            {
                cout << "-1";
                return 0;
            }
            
            found_sep = true;
            sep_pos = i;
        }
    }

    cout << n - sep_pos - 1;
}
