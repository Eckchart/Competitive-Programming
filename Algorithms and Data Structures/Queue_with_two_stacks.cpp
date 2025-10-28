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
    void pop()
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
        const T deleted_nr = this->s2.top().first;  // In case you need it.
        this->s2.pop();
    }
};
