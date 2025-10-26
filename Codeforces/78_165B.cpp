#include <iostream>
#include <algorithm>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
int _min = 1e9;


ULL fast_exp(ULL a, ULL b)
{
    ULL res = 1;
    while (b)
    {
        if (b % 2)
        {
            res *= a;
        }
        a *= a;
        b /= 2;
    }
    return res;
}


bool surpasses(const int &v, const int &k, int n)
{
    n -= v;
    for (int i = 1;; ++i)
    {
        ULL cur_pow = fast_exp(k, i);
        n -= v / cur_pow;
        if (n <= 0)
        {
            return true;
        }
        if (v / cur_pow == 0)
        {
            return false;
        }
    }
}


void binary_search(const int &n, const int &k)
{
    int left = 1, right = n, v;
    while (left <= right)
    {
        v = left + (right - left) / 2;

        if (surpasses(v, k, n))
        {
            _min = min(_min, v);
            right = v - 1; 
        }
        else
        {
            left = v + 1;  
        }
    }

    cout << _min;
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, k;
    cin >> n >> k;

    binary_search(n, k);
}
