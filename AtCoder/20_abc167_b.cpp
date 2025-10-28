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

    int A, B, C, K;
    cin >> A >> B >> C >> K;

    if (A < K)
    {
        K -= A;
    }
    else
    {
        cout << K;
        return 0;
    }
    if (B < K)
    {
        K -= B;
    }
    else
    {
        cout << A;
        return 0;
    }

    // Yes, 'K <= C' by this point.
    cout << A - K;
}
