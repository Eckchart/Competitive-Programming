#include <bits/stdc++.h>
#include <cassert>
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

    int n, GMax;
    cin >> n >> GMax;

    pi obj;
    cin >> obj.first >> obj.second;
    vector<vector<int>> dp(2, vector<int>(GMax + 1));
    for (int weight = obj.first; weight <= GMax; ++weight)
    {
        dp[0][weight] = obj.second;
    }
    for (int i = 1; i < n; ++i)
    {
        cin >> obj.first >> obj.second;

        for (int weight = 1; weight <= GMax; ++weight)
        {
            dp[i & 1][weight] = dp[(i - 1) & 1][weight];

            if (obj.first <= weight)
            {
                dp[i & 1][weight] = max(dp[i & 1][weight], obj.second + dp[(i - 1) & 1][weight - obj.first]);
            }
        }
    }

    cout << dp[(n - 1) & 1][GMax];
}


// For the 'dp' array, note that we always just need the last line, so instead of taking up O(n * GMax), it'll
// take up O(GMax) space; see https://www.infoarena.ro/problema/rucsac, as well.
// Now did it completely in O(GMax) space, by solving the problem (i.e. updating the 'dp' matrix) for each object
// right when it's read ;)


/*
Note that, if you do it in O(n * GMax) complexity, there's something you should probably be aware of:
Say you initialise 'dp' as 'dp[MAX_n][MAX_GMax]', and then you do the 'for' loops (i.e. the ones calculating
the recursions, *not* the one doing the base case) like this:

~~~
for (int weight = 1; weight <= GMax; ++weight)
{
    for (int i = 1; i < n; ++i)
    {
        // calculate recursions.
    }
}
~~~

Then, despite being correct, this will *TLE*, and the reason is the way you access the 'dp' array, which,
due to the order of those two 'for's results in a lot of *CACHE MISSES* (I think that's what it was called).
For instance, if you would've kept the above order of the 'for's, and initialised 'dp' as 'dp[MAX_GMax][MAX_n]',
then you'd have indeed got AC, though this variant is *slower* (difference is 40 ms., in this problem) than
the one in which we initialise 'dp' as 'dp[MAX_n][MAX_GMax]' and then do the 'for's like:

~~~
for (int i = 1; i < n; ++i)
{
    for (int weight = 1; weight <= GMax; ++weight)
    {
        // calculate recursions.
    }
}
~~~

Which is because 'MAX_GMax' is > 'MAX_n', and for some reason, having a bigger value first, then a smaller
value, affects the speed of accessing an array (in this case, matrix) element, and I *DON'T* remember why
this is, but it probably has something to do with *cache* stuff as well, or stuff related to that maybe
*/
