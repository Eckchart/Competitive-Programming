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


int get_res(const int i, const int j, const string &s, vector<vector<int>> &mem)
{
    if (i >= j)
    {
        return 0;
    }

    int &res = mem[i][j];
    if (~res)
    {
        return res;
    }

    if (s[i] == s[j])
    {
        return res = get_res(i + 1, j - 1, s, mem);
    }
    else
    {
        return res = 1 + min(get_res(i + 1, j, s, mem), get_res(i, j - 1, s, mem));
    }
}


void get_str(const int i, const int j, const string &s, vector<char> &res_pal, vector<vector<int>> &mem)
{
    if (i > j)
    {
        return;
    }

    if (s[i] == s[j])
    {
        res_pal.emplace_back(s[i]);
        get_str(i + 1, j - 1, s, res_pal, mem);
    }
    else
    {
        const int choice1 = get_res(i + 1, j, s, mem);
        const int choice2 = get_res(i, j - 1, s, mem);
        const int min_choice = min(choice1, choice2);
        if (choice1 == min_choice)
        {
            res_pal.emplace_back(s[i]);
            get_str(i + 1, j, s, res_pal, mem);
        }
        else
        {
            res_pal.emplace_back(s[j]);
            get_str(i, j - 1, s, res_pal, mem);
        }
    }
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    string s;
    while (cin >> s)
    {
        const int len = s.size();
        vector<vector<int>> mem(len, vector<int>(len, - 1));
        int min_len = get_res(0, len - 1, s, mem);
        vector<char> res_pal;
        get_str(0, len - 1, s, res_pal, mem);

        cout << min_len << " ";
        int res_sz = res_pal.size();
        for (int i = 0; i < res_sz; ++i)
        {
            cout << res_pal[i];
        }
        for (int i = res_sz - 1 - (min_len + len) % 2; ~i; --i)
        {
            cout << res_pal[i];
        }
        cout << "\n";
    }
}
