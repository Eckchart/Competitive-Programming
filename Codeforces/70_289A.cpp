#include <iostream>
using namespace std;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, k;
    long long val = 0;
    cin >> n >> k;

    while (n--)
    {
        int left, right;
        cin >> left >> right;

        val += right - left + 1;
    }

    // Could have also done just: '(k - val % k) % k' !
    cout << k - val % k - k * !(val % k);
}