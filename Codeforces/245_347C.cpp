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


int gcd(int a, int b)
{
    while (b)
    {
        int aux = b;
        b = a % b;
        a = aux;
    }
    return a;
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int n;
    cin >> n;

    int gcd_all = 0, max_nr = 0;
    for (int i = 0; i < n; ++i)
    {
        int nr;
        cin >> nr;

        max_nr = max(max_nr, nr);
        gcd_all = gcd(gcd_all, nr);
    }

    cout << ((max_nr / gcd_all - n) & 1 ? "Alice" : "Bob");
}
