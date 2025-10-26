#include <iostream>
using namespace std;


int main()
{
    cin.sync_with_stdio(0);

    int t;
    cin >> t;

    while (t--)
    {
        int n;
        cin >> n;

        int nr_odd = 0, nr_even = 0, res = 0;
        for (int i = 0; i < n; ++i)
        {
            int nr;
            cin >> nr;

            nr_odd += nr % 2;
            nr_even += nr % 2 == 0;
            if (nr % 2 != i % 2)
            {
                ++res;
            }
        }
        if (nr_odd > n / 2 || nr_even > (n + 1) / 2)
        {
            cout << "-1\n";
            continue;
        }

        cout << res / 2 << "\n";
    }
}