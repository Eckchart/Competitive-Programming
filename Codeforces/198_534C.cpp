#include <iostream>
#include <vector>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;


int main()
{
    cin.sync_with_stdio(0);

    int n;
    LL A;
    cin >> n >> A;

    LL tot_sum = 0;
    vector<int> nrs(n);
    for (int &nr : nrs)
    {
        cin >> nr;

        tot_sum += nr;
    }

    for (const int &nr : nrs)
    {
        int cur_res = 0;

        // MAX.
        // 'nr' remains 'nr'.
        const int &min_val = n - 1;
        LL new_A = A - nr;
        if (min_val > new_A)
        {
            cur_res += min_val - new_A;
        }

        // MIN.
        // 'nr' becomes 1.
        const LL &max_val = tot_sum - nr;
        new_A = A - 1;
        if (new_A > max_val)
        {
            cur_res += new_A - max_val;
        }

        cout << cur_res << " ";
    }
}
