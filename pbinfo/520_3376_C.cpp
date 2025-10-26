#include "bits/stdc++.h"
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pll = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;
// #define LOCAL
#ifdef LOCAL
ifstream cin("input.txt");
ofstream cout("output2.txt");
#else
ifstream cin("asciimat.in");
ofstream cout("asciimat.out");
#endif
#define cin ::cin
#define cout ::cout
const int BIN_SIZE = 7;


int main()
{
    int task;
    cin >> task;
    string word;
    vector<string> mat;
    int K, max_word_len{};
    while (cin >> word)
    {
        if (all_of(begin(word), end(word), ::isdigit))
        {
            K = stoi(word);
            break;
        }
        max_word_len = max(max_word_len, (int)word.size());
        mat.emplace_back("");
        for (const char chr : word)
        {
            mat.back().append(bitset<BIN_SIZE>(chr).to_string());
        }
    }
    for (string &row : mat)
    {
        for (int to_add = BIN_SIZE * max_word_len - row.size(); to_add--; row.push_back('0'))
            ;
    }
    const int nr_lines = mat.size(), nr_cols = BIN_SIZE * max_word_len;
    vector<vector<int>> pref(nr_lines, vector<int>(nr_cols));
    for (int i = 0; i < nr_lines; ++i)
    {
        for (int j = 0; j < nr_cols; ++j)
        {
            if (i == 0 && j == 0)
            {
                pref[i][j] = mat[i][j] == '1';
            }
            else if (i == 0)
            {
                pref[i][j] = pref[i][j - 1] + (mat[i][j] == '1');
            }
            else if (j == 0)
            {
                pref[i][j] = pref[i - 1][j] + (mat[i][j] == '1');
            }
            else
            {
                pref[i][j] = pref[i - 1][j] + pref[i][j - 1] - pref[i - 1][j - 1] + (mat[i][j] == '1');
            }
        }
    }

    auto get_2d_sum = [&pref](const int tll, const int tlc, const int brl, const int brc) -> int
    {
            /* assert(brl >= tll && brc >= tlc); */
        return pref[brl][brc] - (tlc ? pref[brl][tlc - 1] : 0) - (tll ? pref[tll - 1][brc] : 0) + (tll && tlc ? pref[tll - 1][tlc - 1] : 0);
    };
    
    if (task == 1)
    {
        int left = 1, right = min(nr_lines, nr_cols), mid, ans{};
        while (left <= right)
        {
            mid = (left + right) / 2;
            bool found_square{false};
            for (int i = 0; i + mid - 1 < nr_lines && !found_square; ++i)
            {
                for (int j = 0; j + mid - 1 < nr_cols && !found_square; ++j)
                {
                    found_square |= get_2d_sum(i, j, i + mid - 1, j + mid - 1) == mid * mid;
                }
            }
            if (found_square)
            {
                    /* assert(mid > ans); */
                ans = mid;
                left = mid + 1;
            }
            else
            {
                right = mid - 1;
            }
        }
        cout << ans;
    }
    else
    {
        int ans{};
        for (int i = 0; i + K - 1 < nr_lines; ++i)
        {
            for (int j = 0; j + K - 1 < nr_cols; ++j)
            {
                ans += get_2d_sum(i, j, i + K - 1, j + K - 1) == K * K;
            }
        }
        cout << ans;
    }
}
