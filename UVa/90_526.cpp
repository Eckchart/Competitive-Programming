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
    if (ret != -1)
    {
        return ret;
    }

    if (s1[n] == s2[m])
    {
        return ret = Levenshtein(s1, s2, n - 1, m - 1, mem);
    }
    else
    {
        int choices[3];
        choices[0] = Levenshtein(s1, s2, n - 1, m, mem);      // Delete s1[n].
        choices[1] = Levenshtein(s1, s2, n, m - 1, mem);      // Insert s2[m] after s1[n].
        choices[2] = Levenshtein(s1, s2, n - 1, m - 1, mem);  // Replace s1[n] by s2[m].

        return ret = 1 + *min_element(choices, choices + 3);
    }
}


int nr_operation = 1;
void BUILD_OUTPUT(const string &s1, const string &s2, const int n, const int m, vector<vector<int>> &mem)
{
    // Nothing should be output anymore (for this testcase) if we enter one of these 2
    // (which is obvious it won't be).
    if (n == -1)
    {
        for (int i = 0; i < m + 1; ++i)
        {
            cout << nr_operation++ << " Insert " << i + 1 << "," << s2[i] << "\n";
        }
        return;
    }
    if (m == -1)
    {
        for (int i = 0; i < n + 1; ++i)
        {
            cout << nr_operation++ << " Delete 1\n";
        }
        return;
    }
    
    if (s1[n] == s2[m])
    {
        BUILD_OUTPUT(s1, s2, n - 1, m - 1, mem);
        return;
    }

    const int choice1 = Levenshtein(s1, s2, n - 1, m, mem);      // Choice representing the deletion of s1[n].
    const int choice2 = Levenshtein(s1, s2, n, m - 1, mem);      // Choice representing the insertion of s2[m] after s1[n].
    const int choice3 = Levenshtein(s1, s2, n - 1, m - 1, mem);  // Choice representing the replacement of s1[n] by s2[m].
    const int min_choice = min({choice1, choice2, choice3});

    if (min_choice == choice1)
    {
        cout << nr_operation++ << " Delete " << n + 1 << "\n";
        BUILD_OUTPUT(s1, s2, n - 1, m, mem);
    }
    else if (min_choice == choice2)
    {
        cout << nr_operation++ << " Insert " << n + 2 << "," << s2[m] << "\n";
        BUILD_OUTPUT(s1, s2, n, m - 1, mem);
    }
    else
    {
        cout << nr_operation++ << " Replace " << n + 1 << "," << s2[m] << "\n";
        BUILD_OUTPUT(s1, s2, n - 1, m - 1, mem);
    }
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    string s1, s2;
    if (!(getline(cin, s1) && getline(cin, s2)))
    {
        return 0;
    }
    while (true)
    {
        const int n = s1.size(), m = s2.size();
        vector<vector<int>> mem(n, vector<int>(m, -1));

        cout << Levenshtein(s1, s2, n - 1, m - 1, mem) << "\n";
        BUILD_OUTPUT(s1, s2, n - 1, m - 1, mem);

        if (getline(cin, s1) && getline(cin, s2))
        {
            cout << "\n";
        }
        else
        {
            return 0;
        }
        nr_operation = 1;
    }
}
