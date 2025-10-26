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


void display(const int nr, const bool option)
{
    if (option)
    {
        cout << "0 " << nr << " 0 ";
    }
    else
    {
        cout << nr << " 0 " << nr << " ";
    }
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int n;
    cin >> n;

    for (int i = 0; i < 3 * n; ++i)
    {
        for (int j = 0; j < 3 * n; j += 3)
        {
            display(n * (i / 3) + j / 3 + 1, (i % 3) % 2);
        }
        cout << "\n";
    }
}
