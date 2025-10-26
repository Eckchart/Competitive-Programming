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


int gcd(int a, int b)
{
    while (b)
    {
        int temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int a, b;
    cin >> a >> b;

    vector<int> common_divs;
    int _gcd = gcd(a, b);
    for (int div = 1; div * div <= _gcd; ++div)
    {
        if (_gcd % div == 0)
        {
            common_divs.emplace_back(div);
            if (div * div != _gcd)
            {
                common_divs.emplace_back(_gcd / div);
            }
        }
    }
    sort(begin(common_divs), end(common_divs), greater<int>());
    
    int n;
    cin >> n;

    while (n--)
    {
        int low, high;
        cin >> low >> high;

        // res = highest number (in the array) <= 'high'.
        // if the array ('common_divs' in this case) is sorted in ascending order, one can also do
        // 'res = *lower_bound(common_divs.rbegin(), commond_divs.rend(), high, greater<int>());'
        // for an equivalent result.
        int res = *lower_bound(begin(common_divs), end(common_divs), high, greater<int>());
        cout << (res < low ? -1 : res) << "\n";
    }
}


// Source of this optimisation: https://pastebin.com/xZS23ciu, or https://codeforces.com/blog/entry/1717.
// My runtime with std::set (like in the source): 312 ms; my runtime with std::vector (current program): 92 ms :O
