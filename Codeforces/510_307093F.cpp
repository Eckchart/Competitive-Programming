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


int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int n;
    ll k;
    cin >> n >> k;

    vector<ll> a(n);
    for (auto &nr : a)
    {
        cin >> nr;
    }

    Sliding_Window<ll> sw1([](const ll nr1, const ll nr2) -> ll { return min(nr1, nr2); });
    Sliding_Window<ll> sw2([](const ll nr1, const ll nr2) -> ll { return max(nr1, nr2); });
    int left{};
    ll ans{};
    for (int right = 0; right < n; ++right)
    {
        sw1.add(a[right]), sw2.add(a[right]);
        for ( ; sw2.get() - sw1.get() > k; ++left)
        {
            sw1.remove(), sw2.remove();
        }
        ans += (right - left + 1);
    }

    cout << ans;
}


// Codeforces EDU, "Two Pointers Method", Step 2, Practice.
