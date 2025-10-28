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


inline pii operator-(const pii &p1, const pii &p2)
{
    return {p1.first - p2.first, p1.second - p2.second};
}


inline int cross_product(const pii &p1, const pii &p2)
{
    return p1.first * p2.second - p1.second * p2.first;
}


inline int sq(const int a)
{
    return a * a;
}


inline int sq_mag(const pii &p)
{
    return sq(p.first) + sq(p.second);
}


int CCW(const pii &p0, const pii &p1, const pii &p2)
{
    const pii v1(p1 - p0), v2(p2 - p0);
    if (cross_product(v1, v2) > 0)
    {
        return +1;
    }
    if (cross_product(v1, v2) < 0)
    {
        return -1;
    }
    if (v1.first * v2.first < 0 || v1.second * v2.second < 0)
    {
        return -1;
    }
    if (sq_mag(v1) < sq_mag(v2))
    {
        return +1;
    }

    return 0;
}


bool seg_seg_intersect(const pii &p1, const pii &p2, const pii &p3, const pii &p4)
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

    int N;
    cin >> N;

    while (N--)
    {
        int M;
        cin >> M;

        vector<pair<pii, pii>> segs(M);
        for (auto &seg : segs)
        {
            cin >> seg.first.first >> seg.first.second >> seg.second.first >> seg.second.second;
        }

        vector<bool> is_del(M);
        for (int i = 0; i < M; ++i)
        {
            for (int j = i + 1; j < M; ++j)
            {
                const auto &seg1 = segs[i], &seg2 = segs[j];
                
                if (seg_seg_intersect(seg1.first, seg1.second, seg2.first, seg2.second))
                {
                    is_del[i] = is_del[j] = true;
                }
            }
        }

        cout << count(begin(is_del), end(is_del), 0) << "\n";
    }
}
