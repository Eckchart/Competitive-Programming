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
const int MAX_N = 31;
// if res[q] = 1, then first option,
// if res[q] = 0, then second option,
// if res[q] = -1, then third option.
vector<int> res(MAX_N + 1);


bool is_prime(int a)
{
    if (a == 2 || a == 3)
    {
        return true;
    }
    if (a % 2 == 0 || a % 3 == 0 || a < 2)
    {
        return false;
    }
    // If we don't use long long, the case where 'a' = 2^31 - 1 fails,
    // i.e. it results in erroneous output.
    for (LL i = 5; i * i <= a; i += 6)
    {
        if (a % i == 0 || a % (i + 2) == 0)
        {
            return false;
        }
    }
    return true;
}


void precalc()
{
    // In the given constraints, we have 1 < n <= 31, thus 'n' cannot be 1
    // (or at least it's specified that it shouldn't be).
    for (int n = 2; n <= 31; ++n)
    {
        if (is_prime((1LL << n) - 1))
        {
            res[n] = 1;
        }
        else if (!is_prime(n))
        {
            res[n] = -1;
        }
    }
}


int main()
{
    precalc();
    
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int n;
    while (cin >> n && n)
    {
        switch (res[n])
        {
        case 1:
            cout << "Perfect: " << (1LL << (n - 1)) * ((1LL << n) - 1) << "!\n";
            break;

        case 0:
            cout << "Given number is prime. But, NO perfect number is available.\n";
            break;

        default:  // res[n] = -1
            cout << "Given number is NOT prime! NO perfect number is available.\n";
        }
    }
}
