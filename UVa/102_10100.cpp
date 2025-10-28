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

    string line1, line2;
    for (int CASE_NR = 1; getline(cin, line1) && getline(cin, line2); ++CASE_NR)
    {
        cout << setw(2);
        if (line1.empty() || line2.empty())
        {
            cout << CASE_NR << ". Blank!\n";
            continue;
        }
        
        vector<string> words[2];
        words[0].emplace_back("");
        words[1].emplace_back("");
        bool sec_line = false;
        for (const string &line : {line1, line2})
        {
            istringstream line_str(line);

            string read_word, cur_word;
            while (line_str >> read_word)
            {
                for (const char chr : read_word)
                {
                    if (!isalpha(chr) && !cur_word.empty())
                    {
                        words[sec_line].emplace_back(cur_word);
                        cur_word.clear();
                    }
                    else if (isalpha(chr))
                    {
                        cur_word += chr;
                    }
                }
                if (!cur_word.empty())
                {
                    words[sec_line].emplace_back(cur_word);
                    cur_word.clear();
                }
            }
            sec_line = true;
        }

        const int len1 = words[0].size() - 1, len2 = words[1].size() - 1;
        vector<vector<int>> dp(len1 + 1, vector<int>(len2 + 1));
        for (int i = 1; i <= len1; ++i)
        {
            for (int j = 1; j <= len2; ++j)
            {
                if (words[0][i] == words[1][j])
                {
                    dp[i][j] = dp[i - 1][j - 1] + 1;
                }
                else
                {
                    dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
                }
            }
        }

        cout << CASE_NR << ". Length of longest match: " << dp[len1][len2] << "\n";
    }
}
