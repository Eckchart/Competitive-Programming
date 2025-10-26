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
vector<vector<int>> mat;
int n, m;


bool is_symmetric(const vector<vector<int>> &mat, int nr_lines)
{
    for (int i = 0; i * 2 < nr_lines; ++i)
    {
        for (int j = 0; j < m; ++j)
        {
            if (mat[i][j] != mat[nr_lines - i - 1][j])
            {
                return false;
            }
        }
    }

    return true;
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    cin >> n >> m;

    mat.resize(n, vector<int>(m));
    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j < m; ++j)
        {
            cin >> mat[i][j];
        }
    }

    for (; is_symmetric(mat, n) && n % 2 == 0; n /= 2)
        ;

    cout << n;
}
