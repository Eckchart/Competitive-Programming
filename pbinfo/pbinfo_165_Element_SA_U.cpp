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
int A[100][100];


int nr_sa(int a[100][100], int n, int m)
{
    int min_line[100], max_line[100], min_col[100], max_col[100];
    fill(begin(min_line), end(min_line), (1ll << 31) - 1);
    fill(begin(max_line), end(max_line), -(1ll << 31));
    fill(begin(min_col), end(min_col), (1ll << 31) - 1);
    fill(begin(max_col), end(max_col), -(1ll << 31));
    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j < m; ++j)
        {
            min_line[i] = min(min_line[i], a[i][j]);
            max_line[i] = max(max_line[i], a[i][j]);
            min_col[j] = min(min_col[j], a[i][j]);
            max_col[j] = max(max_col[j], a[i][j]);
        }
    }

    int nr_sa{};
    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j < m; ++j)
        {
            if ((a[i][j] == min_line[i] && a[i][j] == max_col[j]) || (a[i][j] == max_line[i] && a[i][j] == min_col[j]))
            {
                ++nr_sa;
            }
        }
    }

    return nr_sa;
}


void ex()
{
    A[0][0] = 5, A[0][1] = 2,
    A[0][2] = 8, A[0][3] = 4, A[0][4] = 9,
    A[0][5] = 3, A[1][0] = 7, A[1][1] = 1, A[1][2] = 6, A[1][3] = 3,
    A[1][4] = 8, A[1][5] = 5;
}


int main()
{
   // A[0][0] = 2, A[0][1] = 2, A[1][0] = 2, A[1][1] = 2;
    ex();
    std::cout << nr_sa(A, 2, 2);
    return 0;
}