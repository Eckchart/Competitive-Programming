#include <iostream>
using namespace std;
using ULL = unsigned long long;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    ULL n, k;
    cin >> n >> k;
    if (k <= (n + 1) / 2)
    {
        cout << 2 * k - 1;
    }
    else
    {
        cout << 2 * (k - (n + 1) / 2);
    }
}