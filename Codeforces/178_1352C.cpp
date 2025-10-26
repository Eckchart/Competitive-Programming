#include <iostream>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;


int main()
{
    cin.sync_with_stdio(0);

    int t;
    cin >> t;

    while (t--)
    {
        int n, k;
        cin >> n >> k;

        int last = k / n;
        k += k / n;
        while (k / n - last > 0)
        {
            int aux = k / n;
            k += k / n - last;
            last = aux;
        }
        cout << k << "\n";
    }
}
