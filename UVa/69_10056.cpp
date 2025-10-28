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
    cout.precision(4);
    cout.setf(ios::fixed);

    int S;
    cin >> S;

    while (S--)
    {
        int N, I;
        LD p;
        cin >> N >> p >> I;

        if (p == 0)
        {
            cout << 0.0 << "\n";
        }
        else
        {
            cout << (p * powl(1 - p, I - 1)) / (1 - powl(1 - p, N)) << "\n";
        }
    }
}
