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
        int n, k;
        cin >> n >> k;

        if (k > n)
        {
            cout << "nO\n";
        }
        else
        {
            if ((n - k + 1) % 2)
            {
                cout << "yEs\n";
                for (int i = 0; i < k - 1; ++i)
                {
                    cout << "1 ";
                }
                cout << n - k + 1 << "\n";
            }
            else if (k <= n / 2 && n % 2 == 0)
            {
                cout << "yEs\n";
                for (int i = 0; i < k - 1; ++i)
                {
                    cout << "2 ";
                }
                cout << n - 2 * (k - 1) << "\n";
            }
            else
            {
                cout << "nO\n";
            }
        }
    }
}
