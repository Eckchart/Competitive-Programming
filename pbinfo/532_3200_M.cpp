#include "bits/stdc++.h"
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pll = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;
// #define LOCAL
#ifdef LOCAL
ifstream cin("input.txt");
ofstream cout("output2.txt");
#endif
#define cin ::cin
#define cout ::cout


int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int n, k;
    cin >> n >> k;
    int aux_n = n, sum_digs{}, nr_digs{};
    do
    {
        sum_digs += aux_n % 10;
        ++nr_digs;
    } while (aux_n /= 10);
    const int r9 = ((sum_digs % 9) * (k % 9)) % 9;
    int r8{};
    if (nr_digs >= 3)
    {
        r8 = (n % 1000) % 8;
    }
    else
    {
        string cur_nr = to_string(n);
        for ( ; --k && cur_nr.size() < 3; cur_nr += to_string(n))
            ;
        r8 = (stoi(cur_nr) % 1000) % 8;
    }
    const int M = 72;
    cout << ((9 * r8 - 8 * r9) % M + M) % M;
}
