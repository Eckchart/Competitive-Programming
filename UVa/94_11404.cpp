// O(N^3) SOLUTION.

/*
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


pair<int, string> get_best(const pair<int, string> &res1, const pair<int, string> &res2)
{
    if (res1.first > res2.first)
    {
        return res1;
    }
    if (res2.first > res1.first)
    {
        return res2;
    }
    return res1.second < res2.second ? res1 : res2;
}


pair<int, string> solve(const int i, const int j, const string &s, vector<vector<pair<int, string>>> &mem)
{
    if (i > j)
    {
        return {0, ""};
    }
    
    auto &res = mem[i][j];
    if (~res.first)
    {
        return res;
    }
    
    if (s[i] == s[j])
    {
        const auto rec_res = solve(i + 1, j - 1, s, mem);
        res.first = 1 + (i != j) + rec_res.first;
        res.second = s[i] + rec_res.second + (i == j ? "" : string(1, s[j]));
        return res;
    }

    return res = get_best(solve(i + 1, j, s, mem), solve(i, j - 1, s, mem));
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    string s;
    while (cin >> s)
    {
        const int len = s.size();
        vector<vector<pair<int, string>>> mem(len, vector<pair<int, string>>(len, {-1, ""}));
        cout << solve(0, len - 1, s, mem).second + "\n";
    }
}
*/


// O(N^2) SOLUTION.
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
#include <set>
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
int key = 1, mem_len[1000][1000], mem_vis[1000][1000];
string mem_str[1000][1000];


int BUILD_MAX_LEN(const int i, const int j, const string &s)
{
    if (i > j)
    {
        return 0;
    }

    int &ret = mem_len[i][j];
    if (mem_vis[i][j] == key)
    {
        return ret;
    }
    mem_vis[i][j] = key;

    if (s[i] == s[j])
    {
        return ret = 1 + (i != j) + BUILD_MAX_LEN(i + 1, j - 1, s);
    }

    return ret = max(BUILD_MAX_LEN(i + 1, j, s), BUILD_MAX_LEN(i, j - 1, s));
}


string BUILD_STRING(const int i, const int j, const string &s)
{
    if (i > j)
    {
        return "";
    }

    string &ret = mem_str[i][j];
    if (mem_vis[i][j] == -key)
    {
        return ret;
    }
    mem_vis[i][j] = -key;

    if (s[i] == s[j])
    {
        return ret = s[i] + BUILD_STRING(i + 1, j - 1, s) + (i == j ? "" : string(1, s[i]));
    }

    const int choice1 = mem_len[i + 1][j];
    const int choice2 = mem_len[i][j - 1];
    if (choice1 == choice2)
    {
        return ret = min(BUILD_STRING(i + 1, j, s), BUILD_STRING(i, j - 1, s));
    }

    const int max_choice = max(choice1, choice2);
    if (choice1 == max_choice)
    {
        return ret = BUILD_STRING(i + 1, j, s);
    }
    return ret = BUILD_STRING(i, j - 1, s);  // choice2 = max_choice.
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    string s;
    while (cin >> s)
    {
        const int len = s.size();

        BUILD_MAX_LEN(0, len - 1, s);

        cout << BUILD_STRING(0, len - 1, s) + "\n";

        ++key;
    }
}
