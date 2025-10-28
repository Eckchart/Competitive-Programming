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
using ULL = int long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
using pld = pair<LD, LD>;
using big_nr = int[2000];


void convert(const string stringed_nr, big_nr p)
{
    p[0] = stringed_nr.size();
    for (int i = 1; i <= p[0]; ++i)
    {
        p[i] = stringed_nr[p[0] - i] - '0';
    }
}


int Compare(big_nr x, big_nr y)
{
    while (x[0] > 1 && x[x[0]] == 0)
    {
        --x[0];
    }
    while (y[0] > 1 && y[y[0]] == 0)
    {
        --y[0];
    }

    if (x[0] != y[0])
    {
        return x[0] < y[0] ? -1 : 1;
    }

    int i;
    for (i = x[0]; x[i] == y[i] && i > 0; --i);

    if (i == 0)
    {
        return 0;
    }
    return x[i] < y[i] ? -1 : 1;
}


void Multiply(big_nr x, big_nr y)
{
    int t = 0;
    big_nr z;
    z[0] = x[0] + y[0] - 1;
    for (int i = 1; i <= x[0] + y[0]; ++i)
    {
        z[i] = 0;
    }
    for (int i = 1; i <= x[0]; ++i)
    {
        for (int j = 1; j <= y[0]; ++j)
        {
            z[i + j - 1] += x[i] * y[j];
        }
    }
    for (int i = 1; i <= z[0]; ++i, t /= 10)
    {
        t += z[i];
        z[i] = t % 10;
    }
    if (t != 0)
    {
        z[++z[0]] = t;
    }
    for (int i = 0; i <= z[0]; ++i)
    {
        x[i] = z[i];
    }
}


void set_big_nr(int nr, big_nr res_big_nr)
{
    int nr_digits = log10(nr) + 1;
    res_big_nr[0] = nr_digits;
    for (int i = 1; i <= res_big_nr[0]; ++i)
    {
        res_big_nr[i] = nr % 10;
        nr /= 10;
    }
}


// After this, storage = a^b.
void big_fast_exp(big_nr a, int b, big_nr storage)
{
    storage[0] = storage[1] = 1;
    while (b)
    {
        if (b % 2)
        {
            Multiply(storage, a);
        }
        if (b > 1)
        {
            Multiply(a, a);
        }
        b /= 2;
    }
}


int b_search(const int n, big_nr p)
{
    int left = 1, right = 1e9, mid;
    big_nr cur_k, k;
    while (left <= right)
    {
        mid = (left + right) / 2;
        set_big_nr(mid, cur_k);
        big_fast_exp(cur_k, n, k);
        int comp_res = Compare(k, p);

        if (comp_res == 0)
        {
            return mid;
        }
        
        if (comp_res == -1)
        {
            left = mid + 1;
        }
        else
        {
            right = mid - 1;
        }
    }
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int n;
    string str_p;

    while (cin >> n >> str_p)
    {
        big_nr p;
        convert(str_p, p);

        cout << b_search(n, p) << "\n";
    }
}


/*

Apparently, you can also just do:

'int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cout.precision(0);
    cout.flags(ios::fixed);

    LD n, p;
    while (cin >> n >> p)
    {
        cout << powl(p, 1 / n) << "\n";
    }
}'
(also works if you do 'double n, p' instead)

*/
