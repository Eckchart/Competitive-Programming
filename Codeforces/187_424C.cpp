#include <iostream>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;


int get_xor_range(const int &left, const int &right)
{
    auto get_xor_from_1 = [](const int &bound) -> int
    {
        switch (bound & 3)
        {
        case 0:
            return bound;
        case 1:
            return 1;
        case 2:
            return bound + 1;
        
        default:
            return 0;
        }
    };

    return get_xor_from_1(right) ^ get_xor_from_1(left - 1);
}


int main()
{
    cin.sync_with_stdio(0);

    int n;
    cin >> n;

    int res = 0;
    for (int i = 0; i < n; ++i)
    {
        int nr;
        cin >> nr;

        res ^= nr;
    }

    for (int cur_col = 2; cur_col <= n; ++cur_col)
    {
        if ((n / cur_col) % 2)
        {
            res ^= get_xor_range(1, cur_col - 1);
        }
        res ^= get_xor_range(1, n % cur_col);
    }

    cout << res;
}