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
ifstream cin("lowmem.in");
ofstream cout("lowmem.out");
#endif
#define cin ::cin
#define cout ::cout


int main()
{
    int n, k;
    cin >> n >> k;
    int t;
    while (cin >> t) {};
    cin.close();
    cin.open("lowmem.in");
    cin >> n >> k;
    int ans{}, cur_nr_elems_read{};
    for (int nr; cin >> nr; ++cur_nr_elems_read)
    {
        if (nr > t)
        {
            ans += max(0, cur_nr_elems_read - k + 1);
            while (cin >> nr && nr > t)
                ;
            cur_nr_elems_read = 0;
        }
    }
    ans += max(0, cur_nr_elems_read - k + 1);
    cout << ans;
}


// Avarcolaci trick ;o
