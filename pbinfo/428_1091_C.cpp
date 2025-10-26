#include <fstream>
#include <iostream>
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
#include <tuple>
#include <forward_list>
#include <array>
#include <cstring>
#include <cmath>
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
using big_nr = int[3000];


void multiply(big_nr x, int y)
{
    int t = 0;
    for (int i = 1; i <= x[0]; ++i, t /= 10)
    {
        t += x[i] * y;
        x[i] = t % 10;
    }
    while (t != 0)
    {
        x[++x[0]] = t % 10;
        t /= 10;
    }
}


void Multiply(big_nr x, big_nr y, big_nr z)
{
    int t = 0;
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
    for (i = x[0]; x[i] == y[i] && i > 0; --i)
        ;

    if (i == 0)
    {
        return 0;
    }
    return x[i] < y[i] ? -1 : 1;
}


void Subtract(big_nr x, big_nr y)
{
    for (int i = 1, j; i <= x[0]; ++i)
    {
        if (x[i] >= y[i])
        {
            x[i] -= y[i];
        }
        else
        {
            j = i + 1;
            while (x[j] == 0)
            {
                x[j++] = 9;
            }
            --x[j];
            x[i] = 10 + x[i] - y[i];
        }
    }
    for (; x[x[0]] == 0 && x[0] > 1; --x[0])
        ;
}


void Divide(big_nr A, big_nr B, big_nr C)
{
    big_nr R = {1, 0};
    C[0] = A[0];
    for (int i = A[0]; i; --i)
    {
        multiply(R, 10);
        R[1] = A[i];
        C[i] = 0;
        while (Compare(B, R) != 1)
        {
            C[i]++;
            Subtract(R, B);
        }
    }
    while (!C[C[0]] && C[0] > 1)
    {
        C[0]--;
    }
}


void set_fac(const int nr, big_nr p)
{
    for (int i = 2; i <= nr; ++i)
    {
        multiply(p, i);
    }
}


int main()
{
    ifstream cin("expozitie.in");
    ofstream cout("expozitie.out");

    int n, d, k;
    cin >> n >> d >> k;

    if (k * d > n)
    {
        cout << "0";
        return 0;
    }

    big_nr num{1, 1}, denom1{1, 1}, denom2{1, 1};
    set_fac(n - (k - 1) * d - 1, num);  // num = (n - (k - 1) * d - 1)!
    set_fac(n - k * d, denom1);  // denom1 = (n - k * d)!
    set_fac(d - 1, denom2);  // denom2 = (d - 1)!

    big_nr denom;
    Multiply(denom1, denom2, denom);  // denom = denom1 * denom2

    big_nr res;
    Divide(num, denom, res);  // res = num / denom

    // Display.
    for (int i = res[0]; i >= 1; --i)
    {
        cout << res[i];
    }
}


// I guess it would have been simpler to use the recurrence formula to calculate the combinations,
// regarding the implementation at least ;)
