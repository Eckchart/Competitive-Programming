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


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int N;
    cin >> N;

    vector<pii> rolls(N);
    for (pii &roll : rolls)
    {
        cin >> roll.first >> roll.second;
    }

    for (int i = 0; i + 2 < N; ++i)
    {
        bool have_eq = true;
        for (int j = 0; j <= 2 && have_eq; ++j)
        {
            have_eq &= rolls[i + j].first == rolls[i + j].second;
        }

        if (have_eq)
        {
            cout << "Yes";
            return 0;
        }
    }

    cout << "No";
}
