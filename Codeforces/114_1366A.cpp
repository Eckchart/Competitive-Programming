#include <iostream>
#include <algorithm>
using namespace std;


int main()
{
    cin.sync_with_stdio(0);

    short t;

    cin >> t;
    while (t--)
    {
        int a, b;
        cin >> a >> b;

        cout << min({a, b, (a + b) / 3}) << "\n";
    }
}