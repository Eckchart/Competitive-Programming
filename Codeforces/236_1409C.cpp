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

    int t;
    cin >> t;

    while (t--)
    {
        int n, x, y;
        cin >> n >> x >> y;

        for (int r = 1; r <= y - x; ++r)
        {
            if ((y - x) % r == 0 && n - 1 >= (y - x) / r)
            {
                int below = y;
                while (n && below >= 1)
                {
                    cout << below << " ";
                    below -= r;
                    --n;
                }
                int above = y + r;
                while (n)
                {
                    cout << above << " ";
                    above += r;
                    --n;
                }
                
                break;
            }
        }

        cout << "\n";
    }
}
