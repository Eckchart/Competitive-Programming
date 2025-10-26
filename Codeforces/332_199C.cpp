#include <iostream>
#include <fstream>
#include <cstdio>
#include <string>
#include <stack>
#include <queue>
#include <random>
#include <deque>
#include <cassert>
#include <set>
#include <map>
#include <unordered_set>
#include <unordered_map>
#include <numeric>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <vector>
#include <list>
#include <forward_list>
#include <array>
#include <cstring>
#include <cmath>
#include <tuple>
#include <complex>
#include <bitset>
#include <climits>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using pdd = pair<double, double>;
using pld = pair<ld, ld>;
const ld eps = 1e-12;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    ld k, b, n, t;
    cin >> k >> b >> n >> t;

    if (k == 1)
    {
        cout << (ull)fmaxl(0.0l, ceill(n - (t - 1) / b));
    }
    else
    {
        cout << (ull)fmaxl(0.0l, ceill(n + logl(b + k - 1) / logl(k) - logl(b + t * (k - 1)) / logl(k) - eps));
    }
}


// This solution below is the same as the one above, but we search for the answer, which, in the inequality, is in
// the exponent, with a linear search, instead of "getting" it directly with a formula involving ugly and bug-causing
// floating-point logarithm stuff.

/*

#include <iostream>
#include <fstream>
#include <cstdio>
#include <string>
#include <stack>
#include <queue>
#include <random>
#include <deque>
#include <cassert>
#include <set>
#include <map>
#include <unordered_set>
#include <unordered_map>
#include <numeric>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <vector>
#include <list>
#include <forward_list>
#include <array>
#include <cstring>
#include <cmath>
#include <tuple>
#include <complex>
#include <bitset>
#include <climits>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using pdd = pair<double, double>;
using pld = pair<ld, ld>;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    ll k, b, n, t;
    cin >> k >> b >> n >> t;

    int ans = n;
    if (k == 1)
    {
        for (; ~ans && n - ans <= (t - 1) / b; --ans)
            ;
    }
    else
    {
        ll cur_pow_k = 1;
        for (; ~ans && cur_pow_k <= (t * (k - 1) + b) / (k - 1 + b); cur_pow_k *= k, --ans)
            ;
    }
    cout << ++ans;
}

*/