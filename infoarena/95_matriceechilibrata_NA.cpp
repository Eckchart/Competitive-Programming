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
#else
ifstream cin("matriceechilibrata.in");
ofstream cout("matriceechilibrata.out");
#endif
#define cin ::cin
#define cout ::cout


int main()
{
    int N, M, X, Y;
    cin >> N >> M >> X >> Y;
    if (X * N != Y * M)
    {
        cout << "-1";
        return 0;
    }
    for (int i = 0; i < N; ++i)
    {
        string cur_row(N, '0');
        for (int k = 0; k < X; ++k)
        {
            static int last_col = 0;
            cur_row[last_col++] = '1';
            if (last_col == M)
            {
                last_col = 0;
            }
        }
        cout << cur_row + "\n";
    }
}
