#include "bits/stdc++.h"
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

    int L, N;
    cin >> L >> N;
    cin.ignore();
    vector<string> lines;
    string cur_line;
    for (int i = 0; i < N; ++i)
    {
        getline(cin, cur_line);
        lines.emplace_back(cur_line);
    }
    vector<vector<int>> res(N, vector<int>(L, 1));
    int max_river{};
    for (int i = 0; i < N - 1; ++i)
    {
        const int len1 = lines[i].size(), len2 = lines[i + 1].size();
        for (int j = 1; j < min(len1, len2) - 1; ++j)
        {
            if (!isspace(lines[i][j]))
            {
                continue;
            }
            for (int dir : {-1, 0, 1})
            {
                if (isspace(lines[i + 1][j + dir]))
                {
                    max_river = max(max_river, res[i + 1][j + dir] = max(res[i + 1][j + dir], res[i][j] + 1));
                }
            }
        }
    }
    if (max_river < 2)
    {
        cout << "NU";
    }
    else
    {
        cout << max_river;
    }
}
