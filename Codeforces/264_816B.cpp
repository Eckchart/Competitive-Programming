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
const int MAX_TEMP = 2e5;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int n, k, q;
    cin >> n >> k >> q;
    deque<int> lefts(n), rights(n);
    for (int i = 0; i < n; ++i)
    {
        int left, right;
        cin >> left >> right;

        lefts[i] = left;
        rights[i] = right;
    }
    sort(begin(lefts), end(lefts));
    sort(begin(rights), end(rights));

    vector<int> pref(MAX_TEMP + 1);
    for (int temp = 1; temp <= MAX_TEMP; ++temp)
    {
        static int cur_nr_admissible = 0;

        while (!lefts.empty() && temp == lefts.front())
        {
            ++cur_nr_admissible;
            lefts.pop_front();
        }
        while (!rights.empty() && temp - 1 == rights.front())
        {
            --cur_nr_admissible;
            rights.pop_front();
        }
        
        pref[temp] = pref[temp - 1] + (cur_nr_admissible >= k);
    }

    while (q--)
    {
        int a, b;
        cin >> a >> b;

        cout << pref[b] - pref[a - 1] << "\n";
    }
}


// Note: This can also be quite easily done with difference arrays
