// SOLUTION #1 (EDITORIAL SOLUTION):
/*
#include "bits/stdc++.h"
#include <cassert>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pll = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;


inline int gcd(const int a, const int b)
{
    return b ? gcd(b, a % b) : a;
}


int main()
{
    cin.tie(0)->sync_with_stdio(0);

    // Eratosthenes.
    const int MAX_NR = 1e3;
    bitset<MAX_NR + 1> is_prime = bitset<MAX_NR + 1>{}.set();
    is_prime[0] = is_prime[1] = false;
    vector<int> primes{2};
    for (int j = 4; j <= MAX_NR; j += 2)
    {
        is_prime[j] = false;
    }
    int i;
    for (i = 3; i * i <= MAX_NR; i += 2)
    {
        if (is_prime[i])
        {
            primes.emplace_back(i);
            for (int j = i * i; j <= MAX_NR; j += i)
            {
                is_prime[j] = false;
            }
        }
    }
    for (i += !(i % 2); i <= MAX_NR; i += 2)
    {
        if (is_prime[i])
        {
            primes.emplace_back(i);
        }
    }

    int t;
    cin >> t;

    while (t--)
    {
        int n;
        cin >> n;

        vector<int> a(n);
        int gcd_all{};
        for (auto &nr : a)
        {
            cin >> nr;
            gcd_all = gcd(gcd_all, nr);
        }

        // Factorise the nrs.
        vector<set<int>> pfs(n);
        for (int i = 0; i < n; ++i)
        {
            int cur_nr = a[i] / gcd_all;
            for (const int prime : primes)
            {
                if (prime * prime > cur_nr)
                {
                    break;
                }

                int exp{};
                while (cur_nr % prime == 0)
                {
                    cur_nr /= prime;
                    ++exp;
                }
                if (exp)
                {
                    pfs[i].emplace(prime);
                }
            }
            if (cur_nr > 1)
            {
                pfs[i].emplace(cur_nr);
            }
        }

        int ans{};
        for (int i = 0; i < n; ++i)
        {
            for (const int prime : pfs[i])
            {
                int cur_ans{1};
                // We do *NOT* begin with either pointer from 'i', and instead initialise 'cur_ans' with 1,
                // instead of '0', since if we do it, we'll have to be careful *NOT* to do 'pfs[i].erase(prime)',
                // since that means that 'prime' (which is basically an std::set::iterator) will get *INVALIDATED*
                // and will point to *GARBAGE*, and thus we'll get a segfault for accessing invalid memory.
                int left = (i - 1 + n) % n, right = (i + 1) % n;
                for ( ; pfs[left].count(prime); ++cur_ans, left = (left - 1 + n) % n)
                    ;
                // If we don't erase 'prime' from 'right', we'll actually get TLE for a test like
                // (nr. of steps will be like n * (n - 1), so O(n^2) complexity):
                /* 1
                 * n
                 * 1 2 2 2 2 ... 2 2
                 *'/
                for ( ; pfs[right].count(prime); ++cur_ans, pfs[right].erase(prime), ++right %= n)
                    ;
                ans = max(ans, cur_ans);
            }
        }

        cout << ans << "\n";
    }
}
*/

// SOLUTION #2 (also kinda briefly mentioned in the editorial):
// Note: This can also be done with the same sliding-window-gcd trick,
// but using 2 pointers this time (which is most probably based on the
// observation/idea I describe in the binary search 'while' block).
// Link to such a solution: https://codeforces.com/contest/1547/submission/121980439.
/*
#include "bits/stdc++.h"
#include <cassert>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pll = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;


template<typename T>
class Sliding_Window
{
private:
    stack<pair<T, T>> s1, s2;
    T (*func)(const T, const T);
public:
    Sliding_Window(T (*given_func)(const T, const T))
    {
        this->func = given_func;
    }
    bool empty()
    {
        return this->s1.empty() && this->s2.empty();
    }
    T get()
    {
        assert(!(*this).empty());
        if (this->s1.empty())
        {
            return this->s2.top().second;
        }
        if (this->s2.empty())
        {
            return this->s1.top().second;
        }
        return this->func(this->s1.top().second, this->s2.top().second);
    }
    void add(const T nr)
    {
        if (this->s1.empty())
        {
            this->s1.emplace(nr, nr);
        }
        else
        {
            this->s1.emplace(nr, this->func(nr, this->s1.top().second));
        }
    }
    void remove()
    {
        assert(!(*this).empty());
        if (this->s2.empty())
        {
            while (!this->s1.empty())
            {
                const T nr_to_add = this->s1.top().first;
                this->s1.pop();
                if (this->s2.empty())
                {
                    this->s2.emplace(nr_to_add, nr_to_add);
                }
                else
                {
                    this->s2.emplace(nr_to_add, this->func(nr_to_add, this->s2.top().second));
                }
            }
        }
        this->s2.pop();
    }
};


inline int gcd(const int a, const int b)
{
    return b ? gcd(b, a % b) : a;
}


int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int t;
    cin >> t;

    while (t--)
    {
        int n;
        cin >> n;

        vector<int> a(max(1, 2 * n - 2));
        int gcd_all{};
        for (int i = 0; i < n; ++i)
        {
            cin >> a[i];
            gcd_all = gcd(gcd_all, a[i]);
        }
        for (int i = n, j{}; i < 2 * n - 2; ++i, ++j)
        {
            // To avoid cyclic stuff (should be easier like this ig).
            a[i] = a[j];
        }

        // Checks if there's a (cyclic) interval [i...j] s.t. gcd(a_q) > gcd_all, i <= q <= j
        static auto is_good = [&](const int nr_steps) -> bool
        {
            Sliding_Window<int> sw(gcd);
            int i;
            for (i = 0; i < nr_steps - 1; ++i)
            {
                sw.add(a[i]);
            }
            for ( ; i < 2 * n - 2; ++i)
            {
                sw.add(a[i]);
                if (sw.get() > gcd_all)
                {
                    return true;
                }
                sw.remove();
            }
            return false;
        };

        // Binary search.
        // (It's important that 'ans' be initialised with '0' for the case where all nrs. are equal).
        int min_ans = 0, max_ans = n - 1, mid, ans{};
        while (min_ans <= max_ans)
        {
            mid = (min_ans + max_ans) / 2;

            // If 'mid' is good, then any 'z' <= mid is also good, since removing
            // a number from some interval can only make the gcd of the interval
            // bigger or, *at most*, leave it the same as with the removed number.
            // E.g.: If we have interval [48, 54, 10], its gcd being 2, then, upon
            // removing 10, obtaining the interval [48, 54], the gcd becomes 6 (>= 2),
            // or if we remove 48, we obtain the interval [54, 10], whose gcd remains
            // 2 (>= 2).
            if (is_good(mid))
            {
                min_ans = mid + 1;
                ans = mid;
            }

            else
            {
                max_ans = mid - 1;
            }
        }
        cout << ans << "\n";
    }
}
*/

// SOLUTION #3 (From: https://codeforces.com/blog/entry/92715?#comment-814667):
// (Probably my favourite one, it's like really elegant and cool and simple ;) )
#include "bits/stdc++.h"
#include <cassert>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pll = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;


inline int gcd(const int a, const int b)
{
    return b ? gcd(b, a % b) : a;
}


int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int t;
    cin >> t;

    while (t--)
    {
        int n;
        cin >> n;

        vector<int> a(n);
        for (auto &nr : a)
        {
            cin >> nr;
        }
        vector<pi> to_upd;
        to_upd.reserve(n);
        for (int i = 0; i < n; ++i)
        {
            if (a[(i + 1) % n] % a[i])
            {
                to_upd.emplace_back(i, gcd(a[i], a[(i + 1) % n]));
            }
        }
        int ans;
        vector<pi> new_to_upd;
        new_to_upd.reserve(n);
        for (ans = 0; !to_upd.empty(); ++ans, to_upd = move(new_to_upd))
        {
            // Update initial arr.
            for (const auto &idx : to_upd)
            {
                a[idx.first] = idx.second;
            }

            // Get next updates.
            for (const auto &idx : to_upd)
            {
                if (a[idx.first] % a[(idx.first - 1 + n) % n])
                {
                    new_to_upd.emplace_back((idx.first - 1 + n) % n, gcd(a[(idx.first - 1 + n) % n], a[idx.first]));
                }
            }
        }

        cout << ans << "\n";
    }
}
