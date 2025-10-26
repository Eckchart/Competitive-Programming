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

    int n;
    string s;
    cin >> n >> s;

    char alt_chr = 'r';
    int black1{}, red1{}, black2{}, red2{};
    for (const char str_chr : s)
    {
        if (str_chr != alt_chr)
        {
            ++(str_chr == 'r' ? red1 : black1);
        }
        if (str_chr != 'r' + 'b' - alt_chr)
        {
            ++(str_chr == 'r' ? red2 : black2);
        }
        alt_chr = 'r' + 'b' - alt_chr;
    }

    cout << min(max(black1, red1), max(black2, red2));
}
