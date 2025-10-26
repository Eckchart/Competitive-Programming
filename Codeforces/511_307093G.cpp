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
    T (*func) (const T, const T);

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


inline ll gcd(const ll a, const ll b)
{
    return b ? gcd(b, a % b) : a;
}


int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int n;
    cin >> n;

    vector<ll> a(n);
    for (auto &nr : a)
    {
        cin >> nr;
    }

    int res{n + 1};
    Sliding_Window<ll> sw(gcd);
    for (int left = 0, right{-1}; left < n; ++left, sw.remove())
    {
        if (!sw.empty() && sw.get() == 1)
        {
            res = min(res, right - left + 1);
            continue;
        }
        for (++right; right < n || sw.empty(); ++right)
        {
            sw.add(a[right]);
            if (sw.get() == 1)
            {
                break;
            }
        }
        if (sw.get() == 1)
        {
            res = min(res, right - left + 1);
        }
    }

        /* assert(res > 0); */
    cout << (res == n + 1 ? - 1 : res);
}
