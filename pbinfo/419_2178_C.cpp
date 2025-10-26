#include <fstream>
#include <iostream>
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
#include <tuple>
#include <forward_list>
#include <array>
#include <cstring>
#include <cmath>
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
// This is indexed from 1, btw (as can be quite easily seen).
const int dl[] = {0, -1, -1, 0, 1, 1, 1, 0, -1};
const int dc[] = {0, 0, 1, 1, 1, 0, -1, -1, -1};


int main()
{
    ifstream cin("furnica.in");
    ofstream cout("furnica.out");

    int n, k;
    cin >> n >> k;

    vector<vector<int>> mat(n + 1, vector<int>(n + 1));
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= n; ++j)
        {
            mat[i][j] = (i + j) % 6;
        }
    }

    int nr_crumbs = mat[1][1];
    map<pii, int> occ;
    occ[{1, 1}] = 1;
    mat[1][1] = 0;
    while (k--)
    {
        static pii cur_cell = {1, 1};
        
        int dir;
        cin >> dir;

        cur_cell.first += dl[dir], cur_cell.second += dc[dir];
        nr_crumbs += mat[cur_cell.first][cur_cell.second];
        ++occ[cur_cell];
        mat[cur_cell.first][cur_cell.second] = 0;
    }

    int max_nr_occ = 0;
    vector<int> occs;
    for (const auto &elem : occ)
    {
        max_nr_occ = max(max_nr_occ, elem.second);
        occs.emplace_back(elem.second);
    }

    cout << nr_crumbs << " " << count(begin(occs), end(occs), max_nr_occ);
}
