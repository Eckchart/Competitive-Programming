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


bool is_pal(const int i, const int j, const string &str)
{
    const int len = j - i;
    for (int k = i; 2 * k < j; ++k)
    {
        if (str[k] != str[len - k - 1])
        {
            return false;
        }
    }
    return true;
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    string S;
    cin >> S;
    int len = S.size();

    cout << (is_pal(0, len, S) && is_pal(0, (len - 1) / 2, S) && is_pal((len + 3) / 2 - 1, len, S) ? "Yes" : "No");
}
