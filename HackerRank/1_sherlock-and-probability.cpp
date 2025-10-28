#include <string>
#include <algorithm>
using namespace std;
using LL = long long;
const LL MAX_N = 1e5;


LL gcd(LL a, LL b)
{
    while (b)
    {
        LL aux = b;
        b = a % b;
        a = aux;
    }
    return a;
}


// Problem requested that our solution be contained in this function,
// a few sites do things like this.
string solve(int n, int k, string s)
{
    int nr_ones[MAX_N] = {s[0] == '1'};
    for (int i = 1; i < n; ++i)
    {
        nr_ones[i] = nr_ones[i - 1] + (s[i] == '1');
    }

    LL num = nr_ones[n - 1];
    // Fix the 'i' index (the left index), and then it's obvious that the
    // only 'j's we can choose are those in the range [i + 1, i + k] (we
    // have already counted the cases where i = j and s[i] = s[j] = '1', i.e.
    // the total number of 1s), such that s[j] = '1', i.e. we just need to get
    // the number of *such* 'j's in the range [i + 1, i + k], for every 0 <= i < n,
    // which can easily be done in O(1) with prefix sums!
    for (int i = 0; i < n; ++i)
    {
        if (s[i] != '1')
        {
            continue;
        }
        num += 2 * (nr_ones[min(i + k, n - 1)] - nr_ones[i]);
    }

    LL denom = (LL)n * n;
    LL _gcd = gcd(num, denom);
    num /= _gcd, denom /= _gcd;

    return to_string(num) + "/" + to_string(denom);
}
