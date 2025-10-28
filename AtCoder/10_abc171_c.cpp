#include <iostream>
#include <algorithm>
#include <string>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using pii = pair<int, int>;
using pll = pair<LL, LL>;


int main()
{
    cin.sync_with_stdio(0);

    LL N;
    cin >> N;

    string res;
    while (N)
    {
        --N;
        res += 'a' + N % 26;
        N /= 26;
    }

    reverse(begin(res), end(res));
    cout << res;
}
