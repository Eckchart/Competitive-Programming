#include <iostream>
#include <numeric>
#include <algorithm>
#include <vector>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using pii = pair<int, int>;
using pll = pair<LL, LL>;


int main()
{
    cin.sync_with_stdio(0);

    int N, K;
    cin >> N >> K;

    vector<int> nrs;
    while (N--)
    {
        int nr;
        cin >> nr;

        nrs.emplace_back(nr);
    }

    partial_sort(begin(nrs), begin(nrs) + K, end(nrs));

    cout << accumulate(begin(nrs), begin(nrs) + K, 0);
}
