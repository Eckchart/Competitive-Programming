#include <iostream>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;


int main()
{
    cin.sync_with_stdio(0);

    int t;
    cin >> t;

    while (t--)
    {
        int l, r;
        cin >> l >> r;

        if (l * 2 > r)
        {
            puts("-1 -1");
        }
        else
        {
            cout << l << " " << l * 2 << "\n";
        }
    }
}
