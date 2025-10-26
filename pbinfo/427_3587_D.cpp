#include <iostream>
#include <fstream>
#include <cstdio>
#include <string>
#include <stack>
#include <queue>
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
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
using pld = pair<LD, LD>;
int n;


inline int get_next(const int cur_nr, const vector<int> &nrs)
{
    return nrs[cur_nr];
}


int floyd(const vector<int> &nrs, const int x0)
{
    int tortoise = x0, hare = x0;
    do
    {
        tortoise = get_next(tortoise, nrs);
        hare = get_next(get_next(hare, nrs), nrs);
    } while (tortoise != hare);

    tortoise = x0;  // Or 'hare = x0'.
    while (tortoise != hare)
    {
        tortoise = get_next(tortoise, nrs);
        hare = get_next(hare, nrs);
    }

    return tortoise;  // Or 'return hare'.
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    cin >> n;

    vector<int> nrs(n + 1);
    for (int &nr : nrs)
    {
        cin >> nr;
    }

    int k;
    cin >> k;

    cout << nrs[k - 1] << "\n" << floyd(nrs, nrs[0]);
}


// NON-FLOYD ALTERNATIVE SOLUTION:
// Also see: https://medium.com/solvingalgo/solving-algorithmic-problems-find-a-duplicate-in-an-array-3d9edad5ad41.

/*

#include <iostream>
#include <fstream>
#include <cstdio>
#include <string>
#include <stack>
#include <queue>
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
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
using pld = pair<LD, LD>;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int n;
    cin >> n;

    vector<int> nrs(n + 1);
    for (int &nr : nrs)
    {
        cin >> nr;
    }

    int k;
    cin >> k;
    cout << nrs[k - 1] << "\n";
    
    for (int i = 0; i <= n; ++i)
    {
        if (nrs[abs(nrs[i])] > 0)
        {
            nrs[abs(nrs[i])] *= -1;
        }
        else
        {
            // Here, 'nrs[i]' may not necessarily be negative, so we do have to do 'abs(nrs[i])', and *not*,
            // e.g., '-nrs[i]'.
            cout << abs(nrs[i]);
            return 0;
        }
    }
}

*/
