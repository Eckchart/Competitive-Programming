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


int Levenshtein(const string &s1, const string &s2, const int n, const int m, vector<vector<int>> &mem)
{
    if (n == -1)
    {
        return m + 1;
    }
    if (m == -1)
    {
        return n + 1;
    }

    int &ret = mem[n][m];
    if (~ret)
    {
        return ret;
    }

    if (s1[n] == s2[m])
    {
        return ret = Levenshtein(s1, s2, n - 1, m - 1, mem);
    }
    else
    {
        return ret = 1 + min({Levenshtein(s1, s2, n - 1, m, mem), Levenshtein(s1, s2, n, m - 1, mem), Levenshtein(s1, s2, n - 1, m - 1, mem)});
    }
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    string s, t;
    cin >> s >> t;
    const int len1 = s.size(), len2 = t.size();

    vector<vector<int>> mem(len1, vector<int>(len2, -1));
    cout << Levenshtein(s, t, len1 - 1, len2 - 1, mem);
}
