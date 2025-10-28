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
using CLL = complex<LL>;
using CCLL_AMP = const CLL&;


inline LL CROSS_PRODUCT(CCLL_AMP a, CCLL_AMP b)
{
    return (conj(a) * b).imag();
}


int CCW(CCLL_AMP p0, CCLL_AMP p1, CCLL_AMP p2)
{
    CLL v1(p1 - p0), v2(p2 - p0);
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


bool seg_seg_intersect(CCLL_AMP p1, CCLL_AMP p2, CCLL_AMP p3, CCLL_AMP p4)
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


class BestView
{
public:
    int numberOfBuildings(vector<int> heights)
    {
        int len = heights.size(), res = 0;
        for (int i = 0; i < len; ++i)
        {
            int cur_res = 0;
            for (int j = 0; j < len; ++j)
            {
                if (i == j)
                {
                    continue;
                }
                
                bool have_inter = false;
                for (int k = min(i + 1, j + 1); k < max(i, j); ++k)
                {
                    // Can do this some other way..?
                    have_inter |= seg_seg_intersect(CLL(i, heights[i]), CLL(j, heights[j]), CLL(k, 0), CLL(k, heights[k]));
                }
                if (!have_inter)
                {
                    ++cur_res;
                }
            }
            res = max(res, cur_res);
        }

        return res;
    }
};
