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

    string S;
    cin >> S;

    if (S.size() <= 2)
    {
        bool div = false;
        div |= !(stoi(S) % 8);
        reverse(begin(S), end(S));
        div |= !(stoi(S) % 8);

        cout << (div ? "Yes" : "No");

        return 0;
    }

    int occ[10]{};
    for (const char chr : S)
    {
        ++occ[chr - '0'];
    }

    for (int mult_8 = 104; mult_8 < 1000; mult_8 += 8)
    {
        --occ[mult_8 % 10];
        --occ[(mult_8 / 10) % 10];
        --occ[mult_8 / 100];

        if (occ[mult_8 % 10] >= 0 && occ[mult_8 / 10 % 10] >= 0 && occ[mult_8 / 100] >= 0)
        {
            cout << "Yes";
            return 0;
        }

        ++occ[mult_8 % 10];
        ++occ[(mult_8 / 10) % 10];
        ++occ[mult_8 / 100];
    }

    cout << "No";
}
