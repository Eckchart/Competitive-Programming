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
vector<LL> divs;


void get_divs(const LL nr)
{
    for (LL i = 1; i * i <= nr; ++i)
    {
        if (nr % i == 0)
        {
            divs.emplace_back(i);
            if (i * i != nr)
            {
                divs.emplace_back(nr / i);
            }
        }
    }
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    LL N;
    cin >> N;

    get_divs(N);

    sort(begin(divs), end(divs));
    for (const LL div : divs)
    {
        cout << div << "\n";
    }
}
