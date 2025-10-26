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
        int a, b, x, y, n;
        cin >> a >> b >> x >> y >> n;
        if (a > b)
        {
            swap(a, b);
            swap(x, y);
        }
        LL options[2];
        int aux_n = n, aux_a = a, aux_b = b;
        
        // Choose smaller first.
        if (n >= a - x)
        {
            n -= a - x;
            a = x;
        }
        else
        {
            a -= n;
            n = 0;
        }
        if (n >= b - y)
        {
            b = y;
        }
        else
        {
            b -= n;
        }
        options[0] = (LL)a * b;

        n = aux_n, a = aux_a, b = aux_b;
        
        // Choose bigger first.
        if (n >= b - y)
        {
            n -= b - y;
            b = y;
        }
        else
        {
            b -= n;
            n = 0;
        }
        if (n >= a - x)
        {
            n -= a - x;
            a = x;
        }
        else
        {
            a -= n;
            n = 0;
        }
        options[1] = (LL)a * b;

        cout << min(options[0], options[1]) << "\n";
    }
}
