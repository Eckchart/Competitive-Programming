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

    array<array<int, 3>, 3> A;
    for (int i = 0; i < 3; ++i)
    {
        for (int j = 0; j < 3; ++j)
        {
            cin >> A[i][j];
        }
    }
    int N;
    cin >> N;

    bitset<101> is_marked;
    while (N--)
    {
        int b;
        cin >> b;

        is_marked[b] = 1;
    }

    for (int i = 0; i < 3; ++i)
    {
        if (is_marked[A[i][0]] && is_marked[A[i][1]] && is_marked[A[i][2]])
        {
            cout << "Yes";
            return 0;
        }
    }
    for (int j = 0; j < 3; ++j)
    {
        if (is_marked[A[0][j]] && is_marked[A[1][j]] && is_marked[A[2][j]])
        {
            cout << "Yes";
            return 0;
        }
    }
    if ((is_marked[A[0][0]] && is_marked[A[1][1]] && is_marked[A[2][2]])
        || (is_marked[A[0][2]] && is_marked[A[1][1]] && is_marked[A[2][0]]))
    {
        cout << "Yes";
        return 0;
    }

    cout << "No";
}
