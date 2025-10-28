#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pl = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int N, X;
    string S;
    cin >> N >> X >> S;

    for (const char chr : S)
    {
        if (chr == 'o')
        {
            ++X;
        }
        else
        {
            X = max(0, X - 1);
        }
    }

    cout << X;
}
