#include <iostream>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
const LL &lim = 1e18;


int main()
{
    cin.sync_with_stdio(0);

    int N;
    cin >> N;

    bool zero = false, surpasses = false;
    LL res = 1;
    while (N--)
    {
        LL nr;
        cin >> nr;
        
        if (nr != 0 && res > lim / nr)
        {
            surpasses = true;
        }
        else
        {
            res *= nr;
        }
        zero |= !nr;
    }

    if (zero)
    {
        cout << "0";
        return 0;
    }
    if (surpasses)
    {
        cout << "-1";
        return 0;
    }

    cout << res;
}