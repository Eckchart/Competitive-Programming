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
using CI = complex<int>;
using CCI_AMP = const CI&;


inline int CROSS_PRODUCT(CCI_AMP a, CCI_AMP b)
{
    return (conj(a) * b).imag();
}


inline CI CREATE_VECTOR(CCI_AMP a, CCI_AMP b)
{
    return b - a;
}


int CCW(CCI_AMP p0, CCI_AMP p1, CCI_AMP p2)
{
    CI v1(CREATE_VECTOR(p0, p1)), v2(CREATE_VECTOR(p0, p2));
    if (CROSS_PRODUCT(v1, v2) > 0)
    {
        return +1;
    }
    if (CROSS_PRODUCT(v1, v2) < 0)
    {
        return -1;
    }
    if (v1.real() * v2.real() < 0 || v1.imag() * v2.imag() < 0)
    {
        return -1;
    }
    if (norm(v1) < norm(v2))
    {
        return +1;
    }

    return 0;
}


bool seg_seg_intersect(CCI_AMP p1, CCI_AMP p2, CCI_AMP p3, CCI_AMP p4)
{
    bool x = p1 == p2, y = p3 == p4;
    if (x && y)
    {
        return p1 == p3;
    }
    if (x)
    {
        return CCW(p3, p4, p1) == 0;
    }
    if (y)
    {
        return CCW(p1, p2, p3) == 0;
    }

    return CCW(p1, p2, p3) * CCW(p1, p2, p4) <= 0 && CCW(p3, p4, p1) * CCW(p3, p4, p2) <= 0;
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int t;
    cin >> t;

    while (t--)
    {
        int N;
        cin >> N;

        vector<pair<CI, CI>> segs(N);
        for (auto &seg : segs)
        {
            pii endpoint1, endpoint2;
            cin >> endpoint1.first >> endpoint1.second >> endpoint2.first >> endpoint2.second;
            seg.first = CI(endpoint1.first, endpoint1.second);
            seg.second = CI(endpoint2.first, endpoint2.second);
        }

        int res = N;
        for (int i = 0; i < N - 1; ++i)
        {
            for (int j = i + 1; j < N; ++j)
            {
                const auto &seg1 = segs[i], &seg2 = segs[j];
                
                if (seg_seg_intersect(seg1.first, seg1.second, seg2.first, seg2.second))
                {
                    res += 2;
                }
            }
        }

        cout << res << "\n";
        if (t)
        {
            cout << "\n";
        }
    }
}
