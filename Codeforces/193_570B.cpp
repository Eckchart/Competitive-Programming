#include <iostream>
#include <algorithm>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;


int main()
{
    cin.sync_with_stdio(0);

    int n, m;
    cin >> n >> m;

    // Or also: 'if (m <= n / 2)'.
    if (n - m > m - 1)
    {
        cout << m + 1;
    }
    else
    {
        cout << max(m - 1, 1);
    }
}
