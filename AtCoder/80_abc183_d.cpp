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
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using pdd = pair<double, double>;
using pld = pair<ld, ld>;
const int MAX_TIME = 2e5;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int N, W;
    cin >> N >> W;

    vector<ll> mars(MAX_TIME + 1);
    while (N--)
    {
        int S, T, P;
        cin >> S >> T >> P;

        mars[S] += P;
        mars[T] -= P;
    }

    for (int i = 0; i < MAX_TIME; ++i)
    {
        if ((mars[i] += (i ? mars[i - 1] : 0)) > W)
        {
            cout << "No";

            return 0;
        }
    }
    cout << "Yes";
}

// Complexity of *this* solution is obviously O(N + T), as said in the editorial as well.
