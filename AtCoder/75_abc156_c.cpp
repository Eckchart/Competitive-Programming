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
const int MAX_X = 1e2;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int N;
    cin >> N;

    vector<int> nrs(N);
    for (int &nr : nrs)
    {
        cin >> nr;
    }

    int min_stamina = 1e6;
    for (int cand_x = 1; cand_x <= MAX_X; ++cand_x)
    {
        int cur_stamina = 0;
        for (const int nr : nrs)
        {
            cur_stamina += (nr - cand_x) * (nr - cand_x);
        }

        min_stamina = min(min_stamina, cur_stamina);
    }

    cout << min_stamina;
}
