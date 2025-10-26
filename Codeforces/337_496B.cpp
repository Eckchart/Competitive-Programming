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


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n;
    string init_state;
    cin >> n >> init_state;

    string res(n, '9');
    for (int cur_zero_pos = 0; cur_zero_pos < n; ++cur_zero_pos)
    {
        string cur_state(init_state);  // O(n)
        for (char &dig : cur_state)  // O(n)
        {
            // ((dig - '0') + 10 - (init_state[cur_zero_pos] - '0')) % 10 + '0' = (dig + 10 - init_state[cur_zero_pos]) % 10 + '0'.
            dig = (dig + 10 - init_state[cur_zero_pos]) % 10 + '0';
        }

        rotate(cur_state.rbegin(), cur_state.rbegin() + n - cur_zero_pos, cur_state.rend());  // O(n)
        if (cur_state < res)  // O(n)
        {
            res = cur_state;  // O(n)
        }
    }

    cout << res;
}


// BTW, don't fret: total complexity is about O(4 * n^2 + (n * (n + 1)) / 2) = O(n * (5 * n + 1)) (= O(n^2)), if I'm not wrong.
