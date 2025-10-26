#include <iostream>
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
#include <cctype>
#include <cstring>
#include <cmath>
#include <complex>
#include <bitset>
#include <climits>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;


int main()
{
    cin.sync_with_stdio(0);

    int t;
    cin >> t;

    while (t--)
    {
        int n;
        cin >> n;

        vector<int> a(n), b(n);
        int min_a = 1e9, min_b = 1e9;
        for (int &nr : a)
        {
            cin >> nr;

            min_a = min(min_a, nr);
        }
        for (int &nr : b)
        {
            cin >> nr;

            min_b = min(min_b, nr);
        }
        
        LL res = 0;
        for (int i = 0; i < n; ++i)
        {
            if (a[i] - min_a <= b[i] - min_b)
            {
                res += a[i] - min_a;
                b[i] -= a[i] - min_a;
                res += b[i] - min_b;
                a[i] = min_a, b[i] = min_b;
            }
            else
            {
                res += b[i] - min_b;
                a[i] -= b[i] - min_b;
                res += a[i] - min_a;
                a[i] = min_a, b[i] = min_b;
            }
        }

        cout << /*"r: " << */res << "\n";
    }
}
