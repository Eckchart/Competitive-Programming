#include <iostream>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using pii = pair<int, int>;
using pll = pair<LL, LL>;


int main()
{
    cin.sync_with_stdio(0);

    int x, y;
    cin >> x >> y;

    if (y % 2 == 0 && 2 * x <= y && y <= 4 * x)
    {
        cout << "Yes";
    }
    else
    {
        cout << "No";
    }
}
