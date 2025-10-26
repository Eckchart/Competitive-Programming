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
// #define LOCAL


template<typename T>
class SlidingWindow
{
private:
    stack<pair<T, T>> s1, s2;
    T (*func)(const T, const T);
public:
    SlidingWindow(T (*given_func)(const T, const T))
    {
        this->func = given_func;
    }
    inline bool empty()
    {
        return this->s1.empty() && this->s2.empty();
    }
    T get()
    {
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
    void pop()
    {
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


inline ll gcd(const ll a, const ll b)
{
    return b ? gcd(b, a % b) : a;
}


int main()
{
    cin.tie(0)->sync_with_stdio(0);
#ifdef LOCAL
    ifstream cin("input.txt");
    ofstream cout("output2.txt");
#endif

    int t;
    cin >> t;
    while (t--)
    {
        int n;
        cin >> n;
        vector<ll> a(n);
        for (auto &nr : a)
        {
            cin >> nr;
        }
        vector<ll> diffs(n - 1);
        for (int i = 0; i < n - 1; ++i)
        {
            diffs[i] = abs(a[i + 1] - a[i]);
        }
        int ans{1};
        SlidingWindow<ll> sw(gcd);
        for (int i = 0, j = 0; i < n - 1 && j < n - 1; ++i, sw.pop())
        {
            if (sw.empty())
            {
                sw.add(diffs[j = max(i, j)]);
            }
            for ( ; j + 1 < n - 1 && sw.get() != 1; sw.add(diffs[++j]))
                ;
            ans = max(ans, j - i + 1 + (sw.get() == 1 ? 0 : 1));
        }
        cout << ans << "\n";
    }
}
