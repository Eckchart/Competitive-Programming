#include <iostream>
using namespace std;
using ULL = unsigned long long;
using LL = long long;
using pii = pair<int, int>;
const int MAX_N = 1e5;
int on_pos[MAX_N];


int main()
{
    cin.sync_with_stdio(0);

    int n;
    cin >> n;

    if (n % 2 == 0)
    {
        // See editorial etc.
        cout << "-1";
        return 0;
    }

    for (int i = 0; i < n; ++i)
    {
        // "Translates" to: on position '(i + i) % n' (indexing from 0 to n - 1),
        // of permutations a and b, we have the number 'i'.
        on_pos[(i + i) % n] = i;
    }

    for (int j = 0; j < 2; ++j)
    {
        for (int i = 0; i < n; ++i)
        {
            cout << on_pos[i] << " ";
        }
        cout << "\n";
    }
    for (int i = 0; i < n; ++i)
    {
        cout << i << " ";
    }
}
