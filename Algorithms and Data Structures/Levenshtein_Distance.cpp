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


// - TOP-DOWN MEMOISED VERSION.
// - Computes the Levenshtein distance between the prefixes s1[0...n) and s2[0...m)
//   of 2 strings 's1' and 's2', via gradually "transforming" s1[0...n) into s2[0...m).
// - Time and Space Complexity: O(n * m) (n - len. of first string, m - len. of second string.)
// - Called with: Levenshtein(s1, s2, n - 1, m - 1, mem).
int Levenshtein(const string &s1, const string &s2, const int n, const int m, vector<vector<int>> &mem)
{
    if (n == -1)
    {
        // Optimal choice is to add 'm' characters to s1 (or, equivalently, to delete 'm' characters from s2).
        // (Nr. of characters of s1 = n + 1, nr. of characters of s2 = m + 1,
        // number of characters to add/delete: abs(n + 1 - (m + 1)) = m + 1.)
        return m + 1;
    }
    if (m == -1)
    {
        // Optimal choice is to delete 'n' characters from s1 (or, equivalently, to add 'n' characters to s2).
        // (Nr. of characters of s1 = n + 1, nr. of characters of s2 = m + 1,
        // number of characters to add/delete: abs(n + 1 - (m + 1)) = n + 1.)
        return n + 1;
    }

    int &ret = mem[n][m];
    if (ret != -1)  // or 'if (~ret)' ;p
    {
        return ret;
    }

    if (s1[n] == s2[m])
    {
        // Characters at pos 'i' in s1 and pos 'j' in s2 are equal, so we needn't do anything to them.
        return ret = Levenshtein(s1, s2, n - 1, m - 1, mem);
    }
    else
    {
        // Get the minimum of the following (all possible) operations:
        // Delete s1[n] / Insert s1[n] *AFTER* s2[m], Delete s2[m] / Insert s2[m] *AFTER* s1[n], Replace s1[n] by s2[m] / Replace s2[m] by s1[n].
        return ret = 1 + min({Levenshtein(s1, s2, n - 1, m, mem), Levenshtein(s1, s2, n, m - 1, mem), Levenshtein(s1, s2, n - 1, m - 1, mem)});
    }
}


int main()
{
    string s1 = "a", s2 = "bbaqq";
    cin >> s1 >> s2;
    // mem.assign(s1.size(), vector<int>(s2.size(), -1));
    vector<vector<int>> mem(s1.size(), vector<int>(s2.size(), -1));

    cout << Levenshtein(s1, s2, s1.size() - 1, s2.size() - 1, mem);
}
