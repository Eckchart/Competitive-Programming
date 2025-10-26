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


int get_max_occ(const string str)
{
    vector<int> occ('z' + 1);

    int max_occ = 0;
    for (const char &chr : str)
    {
        max_occ = max(max_occ, ++occ[chr]);
    }

    return max_occ;
}


int check_eqs(const pii max_occs[])
{
    int max_val = 0, pos_max = 0;

    for (int i = 0; i < 3; ++i)
    {
        if (max_occs[i].first > max_val)
        {
            max_val = max_occs[i].first;
            pos_max = i;
        }
    }
    
    // Here is where we actually check for equality (since we had to
    // actually *get* the maximum value beforehand).
    for (int i = 0; i < 3; ++i)
    {
        if (max_occs[i].first == max_val && i != pos_max)
        {
            cout << "Draw";
            exit(0);
        }
    }

    return pos_max;
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int n;
    cin >> n;

    vector<string> strs(3);
    cin >> strs[0] >> strs[1] >> strs[2];
    int len = strs[0].size();

    pii max_occs[3];
    for (int i = 0; i < 3; ++i)
    {
        max_occs[i] = {get_max_occ(strs[i]), n};

        if (max_occs[i].first == len && n == 1)
        {
            --max_occs[i].first;
            max_occs[i].second = 0;
        }
    }
    for (int i = 0; i < 3; ++i)
    {
        int &v1 = max_occs[i].first, &v2 = max_occs[i].second;
        
        v1 = min(v1 + v2, len);
    }

    switch (check_eqs(max_occs))
    {
    case 0:
        cout << "Kuro";

        break;
    case 1:
        cout << "Shiro";
        
        break;

    default:
        cout << "Katie";
    }
}
