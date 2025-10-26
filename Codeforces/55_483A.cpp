#include <iostream>
#include <set>
#include <unordered_map>
#include <vector>
using namespace std;
using ULL = unsigned long long;
unordered_map<ULL, pair<vector<ULL>, vector<ULL>>> coprimes;


ULL euclid_gcd(ULL a, ULL b)
{
    while (b != 0)
    {
        ULL aux = b;
        b = a % b;
        a = aux;
    }
    return a;
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    ULL l, r;
    cin >> l >> r;

    for (ULL b = l + 1; b < r; ++b)
    {
        for (ULL a = l; a < b; ++a)
        {
            if (euclid_gcd(b, a) == 1)
            {
                coprimes[b].first.emplace_back(a);
            }
        }
        for (ULL c = b + 1; c <= r; ++c)
        {
            if (euclid_gcd(b, c) == 1)
            {
                coprimes[b].second.emplace_back(c);
            }
        }
    }

    set<ULL> res;
    for (ULL b = l + 1; b < r; ++b)
    {
        for (ULL a : coprimes[b].first)
        {
            for (ULL c : coprimes[b].second)
            {
                if (euclid_gcd(a, c) != 1)
                {
                    res = {a, b, c};

                    for (const ULL &nr : res)
                    {
                        cout << nr << " ";
                    }

                    return 0;
                }
            }
        }
    }

    cout << -1;
}


// A billion times easier solution would've been:
/*
 * // doing this because otherwise we won't get the two even numbers in our
 * // answer (which would be l and l + 2), if we wouldn't do this, we'd only
 * // have 1 even number (l + 1), and it's not hard to see that you can't do
 * // --l, or anything like that (because of constraints).
 * if (l % 2 != 0)
 *     ++l;
 * 
 * if (l + 2 > r)
 * {
 *     cout << -1; 
 * }
 * else
 * {
 *     cout << l << " " << l + 1 << " " << l + 2;
 * }
 */
