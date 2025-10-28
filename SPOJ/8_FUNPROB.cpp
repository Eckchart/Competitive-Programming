#include <iostream>
#include <iomanip>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;


int main()
{
    cin.sync_with_stdio(0);

    int N, M;
    while (cin >> N >> M, N + M)
    {
        if (N > M)
        {
            cout << setprecision(6) << fixed << 0.0 << "\n";
        }
        else
        {
            cout << setprecision(6) << fixed << (LD)(M + 1 - N) / (M + 1) << "\n";
        }
    }
}
