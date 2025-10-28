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
const int MAX_N = 4e3;


inline int get_rem(const int q, const int p)
{
    return 3 - q - p;
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int N;
    string S;
    cin >> N >> S;

    int idx_of['R' + 1];
    idx_of['R'] = 0, idx_of['G'] = 1, idx_of['B'] = 2;
    vector<vector<int>> chrs_idxs(3);
    vector<int> lens(3);
    bitset<3> exists[MAX_N];
    for (int i = 0; i < N; ++i)
    {
        chrs_idxs[idx_of[S[i]]].emplace_back(i);
        exists[i][idx_of[S[i]]] = true;
        ++lens[idx_of[S[i]]];
    }

    if (chrs_idxs[0].empty() || chrs_idxs[1].empty() || chrs_idxs[2].empty())
    {
        cout << "0";
        return 0;
    }

    LL res = 0;  // Yep, the result actually does not fit in a 32-bit signed integer.
    for (int q = 0; q < 3; ++q)  // i_idx
    {
        for (int p = 0; p < 3; ++p)  // j_idx
        {
            if (p == q)
            {
                continue;
            }

            int beg_j = upper_bound(begin(chrs_idxs[p]), end(chrs_idxs[p]), chrs_idxs[q][0]) - begin(chrs_idxs[p]);
            for (int i = 0; i < lens[q]; ++i)
            {
                for (; beg_j < lens[p] && chrs_idxs[p][beg_j] < chrs_idxs[q][i]; ++beg_j)
                    ;
                if (beg_j == lens[p])
                {
                    break;
                }

                const int r = get_rem(q, p);  // k_idx
                int beg_k = upper_bound(begin(chrs_idxs[r]), end(chrs_idxs[r]), chrs_idxs[p][0]) - begin(chrs_idxs[r]);
                for (int j = beg_j; j < lens[p]; ++j)
                {
                    for (; beg_k < lens[r] && chrs_idxs[r][beg_k] < chrs_idxs[p][j]; ++beg_k)
                        ;
                    if (beg_k == lens[r])
                    {
                        break;
                    }

                    res += lens[r] - beg_k;
                    if (2 * chrs_idxs[p][j] - chrs_idxs[q][i] < N && exists[2 * chrs_idxs[p][j] - chrs_idxs[q][i]][r])
                    {
                        --res;
                    }
                }
            }
        }
    }

    cout << res;
}
