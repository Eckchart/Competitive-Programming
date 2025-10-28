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

    int N;
    cin >> N;
    map<int, int> mars;
    for (int i = 0; i < N; ++i)
    {
        int A, B;
        cin >> A >> B;
        ++mars[A];
        --mars[A + B];
    }
    vector<int> nr_days(N + 1);
    int last_day{}, cur_logged_in{};
    for (const auto &day : mars)
    {
        nr_days[cur_logged_in] += day.first - last_day;
        cur_logged_in += day.second;
        last_day = day.first;
    }
    for (int i = 1; i <= N; ++i)
    {
        cout << nr_days[i] << " ";
    }
}
