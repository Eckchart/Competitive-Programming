#include <iostream>
using namespace std;
using LL = long long;


int main()
{
    cin.sync_with_stdio(0);

    LL l, r;
    cin >> l >> r;

    cout << "YES\n";
    for (LL i = l; i <= r; i += 2)
    {
        cout << i << " " << i + 1 << "\n";
    }
}