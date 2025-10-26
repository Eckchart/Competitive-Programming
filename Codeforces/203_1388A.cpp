#include <iostream>
#include <algorithm>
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

    int t;
    cin >> t;

    while (t--)
    {
        static int n;
        cin >> n;

        if (n < 31)
        {
            cout << "NO\n";
        }
        else
        {
            cout << "YES\n";

            n -= 30;
            vector<int> nrs = {6, 10, 14};
            if (find(begin(nrs), end(nrs), n) != end(nrs))
            {
                ++nrs.back();
                --n;
            }
            nrs.emplace_back(n);
            for (int i = 0; i < 4; ++i)
            {
                cout << nrs[i] << " ";
            }
            cout << "\n";  // Apparently this isn't even necessary.
        }
    }
}
