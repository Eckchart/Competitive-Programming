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

    LL a, b;
    while (cin >> a >> b, a)
    {
        if (a > b)
        {
            swap(a, b);
        }
        if (a == b)
        {
            cout << "Stan wins\n";
            continue;
        }
        
        bool alternate = 0;
        while (a * 2 > b)
        {
            b -= a;
            // Yes, it is true that 'a > b' after the line *just* above.
            swap(a, b);
            alternate ^= 1;
        }
        
        cout << (alternate ? "Ollie wins" : "Stan wins") << "\n";
    }
}
