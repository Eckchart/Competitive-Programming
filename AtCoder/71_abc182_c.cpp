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
int cnt_mod[3];


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    string nr;
    cin >> nr;

    int nr_digs = 0, mod_dig_sum = 0;
    for (const char dig : nr)
    {
        ++cnt_mod[(dig - '0') % 3];
        mod_dig_sum = (mod_dig_sum + dig - '0') % 3;
        ++nr_digs;
    }

    if (mod_dig_sum == 0)
    {
        cout << "0";
    }
    else if (mod_dig_sum == 1)
    {
        if (cnt_mod[1] && nr_digs > 1)
        {
            cout << "1";
        }
        else if (cnt_mod[2] >= 2 && nr_digs > 2)
        {
            cout << "2";
        }
        else
        {
            cout << "-1";
        }
    }
    else  // mod_dig_sum == 2
    {
        if (cnt_mod[2] && nr_digs > 1)
        {
            cout << "1";
        }
        else if (cnt_mod[1] >= 2 && nr_digs > 2)
        {
            cout << "2";
        }
        else
        {
            cout << "-1";
        }
    }
}
