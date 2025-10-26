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

    int t;
    cin >> t;
    
    while (t--)
    {
        int n;
        cin >> n;

        int cur_pow = 1;
        vector<int> nrs;
        while (n)
        {
            if (n % 10 != 0)
            {
                nrs.emplace_back((n % 10) * cur_pow);
            }
            n /= 10;
            cur_pow *= 10;
        }

        cout << nrs.size() << "\n";
        for (const int &nr : nrs)
        {
            cout << nr << " ";
        }
        cout << "\n";
    }
}
