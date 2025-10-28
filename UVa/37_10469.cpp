#include <iostream>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using pii = pair<int, int>;
using pll = pair<LL, LL>;


int main()
{
    cin.sync_with_stdio(0);

    unsigned a, b;
    while (cin >> a >> b)
    {
        // Xor also represents addition without carry *IN BINARY*,
        // since if you have in a position two 1's, you'll get 0
        // (= 1 ^ 1), if you have two 0's, you'll get 0 (= 0 ^ 0),
        // and if you have one 1 and one 0 (in whatever position),
        // you'll get 1 (= 1 ^ 0 = 0 ^ 1).
        cout << (a ^ b) << "\n";
    }
}
