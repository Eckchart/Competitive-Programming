#include <iostream>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using pii = pair<int, int>;
using pll = pair<LL, LL>;


int main()
{
    cin.sync_with_stdio(0);

    int n;
    cin >> n;

    while (n--)
    {
        int s, d;
        cin >> s >> d;

        // For the second condition: the final scores have to be integers
        // I guess, and if 's % 2 != d % 2', they won't be (even if s >= d),
        // so we have to take that into account.
        if (s < d || s % 2 != d % 2)
        {
            cout << "impossible\n";
        }
        else
        {
            cout << (s + d) / 2 << " " << (s - d) / 2 << "\n";
        }
    }
}
