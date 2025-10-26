#include <iostream>
using namespace std;
using ULL = unsigned long long;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, b, d, nr, cnt = 0;
    ULL sum = 0;
    cin >> n >> b >> d;

    while (n--)
    {
        cin >> nr;
        if (nr <= b)
        {
            sum += nr;
        }
        if (sum > d)
        {
            ++cnt;
            sum = 0;
        }
    }

    cout << cnt;
}
