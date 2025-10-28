#include <iostream>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using pii = pair<int, int>;
using pll = pair<LL, LL>;


inline LL get_res(const LL &x)
{
    // This is P(x + 1), not P(x), btw.
    return ((x + 1) * x * (x - 1) * (x - 2)) / 4 + (x + 1) * x * (x - 1) + ((x + 1) * x) / 2;
}


int main()
{
    cin.sync_with_stdio(0);

    int x;
    while (cin >> x)
    {
        cout << get_res(x) << "\n";
    }
}
