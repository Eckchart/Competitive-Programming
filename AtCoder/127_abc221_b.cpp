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

    string S, T;
    cin >> S >> T;
    int cnt_ops{};
    for (int i = 0, len = S.size(); i + 1 < len; ++i)
    {
        if (S[i] != T[i] && S[i + 1] != T[i + 1])
        {
            if (cnt_ops)
            {
                cout << "No";
                return 0;
            }
            if (S[i] != T[i + 1] || S[i + 1] != T[i])
            {
                cout << "No";
                return 0;
            }
            ++cnt_ops;
            swap(S[i], S[i + 1]);
        }
    }
    cout << (S == T ? "Yes" : "No");
}
