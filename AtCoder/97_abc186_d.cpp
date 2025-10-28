#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pl = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int N;
    cin >> N;

    vector<ll> nrs(N);
    for (ll &nr : nrs)
    {
        cin >> nr;
    }
    sort(begin(nrs), end(nrs));

    ll res = 0;
    for (int i = 0; i < N; ++i)
    {
        // The following explanation will use *0-indexing* (it *is* pretty important what
        // indexing you use, in this case, at least for the explanation).
        // nrs[i] * i = number of times 'nrs[i]' will be positive in the summation;
        // nrs[i] * (N - i - 1) = number of times 'nrs[i]' will be negative in the summation.
        // Thus, for some number in the array 'nrs[i]' we will "add" it 'i' times (we'll have
        // '+ nrs[i]' exactly 'i' times out of all the summands) and we will "subtract" it
        // 'N - i - 1' times (we'll have '- nrs[i]' exactly 'N - i - 1' times out of all the summands)
        // This is best understood/visualised by writing each term of the *ORIGINAL* summation
        // given in the problem statement for a small array.
        res += nrs[i] * (2 * i - N + 1);
    }

    cout << res;
}
