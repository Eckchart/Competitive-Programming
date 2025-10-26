#include <iostream>
using namespace std;
unsigned long long int n, k, p;  // 1 <= n, k <= pow(10, 6)

int main()
{
    cin >> n >> k;
    if (n%k <= k - n%k && n > k) cout << n - n%k;
    else if (k - n%k < n%k) cout << n - n%k + k;
    if (n <= k) cout << k;
    return 0;
}


// ID: #382.