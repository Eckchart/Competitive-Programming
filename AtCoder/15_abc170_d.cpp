#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
const int MAX_NR = 1e6;
int cnt[MAX_NR + 1];


int main()
{
    cin.sync_with_stdio(0);

    int N;
    cin >> N;

    vector<int> nrs(N);
    for (int &nr : nrs)
    {
        cin >> nr;
    }

    const int MAX_NR_IN_ARR = *max_element(begin(nrs), end(nrs));
    for (const int &nr : nrs)
    {
        for (int multiple = nr; multiple <= MAX_NR_IN_ARR; multiple += nr)
        {
            ++cnt[multiple];
        }
    }

    int res = 0;
    for (const int &nr : nrs)
    {
        if (cnt[nr] == 1)
        {
            ++res;
        }
    }

    cout << res;
}
