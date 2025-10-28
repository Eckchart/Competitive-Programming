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


// true if nr1 <= nr2, else false.
// leq -> *l*ess-than-or-*eq*ual-to.
bool leq(const string &nr1, const string &nr2)
{
    int len1 = nr1.size(), len2 = nr2.size();
    if (len1 != len2)
    {
        return len1 < len2;
    }

    for (int i = 0; i < len1; ++i)
    {
        if (nr1[i] != nr2[i])
        {
            return nr1[i] < nr2[i];
        }
    }

    return true;
}


class TheNumbersLord
{
public:
    string create(vector<int> numbers, int n)
    {
        string max_elem = to_string(*max_element(begin(numbers), end(numbers)));
        vector<string> str_nrs;
        for (const int &nr : numbers)
        {
            str_nrs.emplace_back(to_string(nr));
        }
        for (int i = 0, len = numbers.size(); i < n - len; ++i)
        {
            str_nrs.emplace_back(max_elem);
        }

        for (int i = 0; i < n - 1; ++i)
        {
            for (int j = i + 1; j < n; ++j)
            {
                if (str_nrs[i] + str_nrs[j] < str_nrs[j] + str_nrs[i])
                {
                    swap(str_nrs[i], str_nrs[j]);
                }
            }
        }

        string res;
        for (const string &str_nr : str_nrs)
        {
            res += str_nr;
        }
        return res;
    }
};
