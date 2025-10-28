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


enum {FIRST_COL, LAST_COL};


int main()
{
    ifstream cin("xcabluri.in");
    ofstream cout("xcabluri.out");

    int N, M;
    cin >> N >> M;

    vector<vector<int>> lines(N + 1, {0, 0});
    int X{};
    for (int line = 1; line <= N; ++line)
    {
        for (int col = 1; col <= M; ++col)
        {
            int nr;
            cin >> nr;
            
            if (col == 1)
            {
                lines[nr][FIRST_COL] = line;
            }
            else if (col == M)
            {
                lines[nr][LAST_COL] = line;
            }
            X = max(X, nr);
        }
    }

    vector<int> cnt_inters(X + 1);
    for (int nr1 = 1; nr1 <= X; ++nr1)
    {
        for (int nr2 = nr1 + 1; nr2 <= X; ++nr2)
        {
            if ((lines[nr1][FIRST_COL] < lines[nr2][FIRST_COL] && lines[nr1][LAST_COL] > lines[nr2][LAST_COL])
                || (lines[nr2][FIRST_COL] < lines[nr1][FIRST_COL] && lines[nr2][LAST_COL] > lines[nr1][LAST_COL]))
            {
                ++cnt_inters[nr1], ++cnt_inters[nr2];
            }
        }
    }

    for (int nr = 1; nr <= X; ++nr)
    {
        cout << cnt_inters[nr] << " ";
    }
}
