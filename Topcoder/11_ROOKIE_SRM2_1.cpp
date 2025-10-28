#include <bits/stdc++.h>
#include <cassert>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pl = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;


class FriendFinder
{
public:
    int distance(string line)
    {
        return abs((int)line.find('S') - (int)line.find('F'));
    }
};

// beginner SRM 2.
