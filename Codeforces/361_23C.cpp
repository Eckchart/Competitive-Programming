#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pl = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int T;
    cin >> T;

    while (T--)
    {
        int N;
        cin >> N;

        vector<array<int, 3>> boxes(2 * N - 1);
        ll tot_nr_oranges{};
        for (int i = 0; i < 2 * N - 1; ++i)
        {
            cin >> boxes[i][0] >> boxes[i][1];
            boxes[i][2] = i;

            tot_nr_oranges += boxes[i][1];
        }
        sort(begin(boxes), end(boxes));

        ll nr_oranges_even{};
        for (int i = 0; i < 2 * N - 1; i += 2)
        {
            nr_oranges_even += boxes[i][1];
        }

        cout << "YES\n";
        if (nr_oranges_even >= (tot_nr_oranges + 1) / 2)
        {
            for (int i = 0; i < 2 * N - 1; i += 2)
            {
                cout << boxes[i][2] + 1 << " ";
            }
        }
        else
        {
            for (int i = 1; i < 2 * N - 1; i += 2)
            {
                cout << boxes[i][2] + 1 << " ";
            }
            cout << boxes[2 * N - 2][2] + 1;
        }

        cout << "\n";
    }
}
