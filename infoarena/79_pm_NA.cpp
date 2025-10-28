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
#ifdef LOCAL
ifstream cin("input.txt");
ofstream cout("output2.txt");
#else
ifstream cin("pm.in");
ofstream cout("pm.out");
#endif


class BIG_NR
{
private:
    static const int BASE = 1e9;
    static const int NR_DIGS_OF_ELEMS = 9;
    static const int MAX_NR_OF_ELEMS = 500;
    array<int, MAX_NR_OF_ELEMS + 1> big_nr{};

public:
    BIG_NR()
    {
        this->big_nr[this->big_nr[0] = 1] = 0;
    }
    BIG_NR(const ll small_nr)
    {
        *this = small_nr;
    }
    friend ostream &operator<<(ostream &os, const BIG_NR &nr)
    {
        os << nr.big_nr[nr.big_nr[0]];
        for (int i = nr.big_nr[0] - 1; i >= 1; --i)
        {
            os << setw(NR_DIGS_OF_ELEMS) << setfill('0') << nr.big_nr[i];
        }
        return os;
    }
    friend void trim(BIG_NR &nr)
    {
        for ( ; nr.big_nr[0] > 1 && nr.big_nr[nr.big_nr[0]] == 0; --nr.big_nr[0])
            ;
    }
    BIG_NR &operator=(ll small_nr)
    {
        this->big_nr[0] = 0;
        do
        {
            this->big_nr[++this->big_nr[0]] = small_nr % BASE;
        } while (small_nr /= BASE);
        return *this;
    }
    friend bool operator==(const BIG_NR &nr1, const BIG_NR &nr2)
    {
        bool are_equal{true};
        for (int i = 0; i <= nr1.big_nr[0] && are_equal; are_equal &= nr1.big_nr[i] == nr2.big_nr[i], ++i)
            ;
        return are_equal;
    }
    bool operator!()
    {
        return (*this == 0 ? 1 : 0);
    }
    friend BIG_NR operator+(BIG_NR res, const BIG_NR &nr)
    {
        bool carry{};
        for (int i = 1; i <= max(res.big_nr[0], nr.big_nr[0]) || carry; ++i)
        {
            if (i == res.big_nr[0] + 1)
            {
                res.big_nr[++res.big_nr[0]] = 0;
            }
            res.big_nr[i] += carry + (i <= nr.big_nr[0] ? nr.big_nr[i] : 0);
            if (carry = res.big_nr[i] >= BASE)
            {
                res.big_nr[i] -= BASE;
            }
        }
        return res;
    }
    friend BIG_NR operator-(BIG_NR res, const BIG_NR &nr)
    {
        bool carry{};
        for (int i = 1; i <= nr.big_nr[0] || carry; ++i)
        {
            res.big_nr[i] -= carry + (i <= nr.big_nr[0] ? nr.big_nr[i] : 0);
            if (carry = res.big_nr[i] < 0)
            {
                res.big_nr[i] += BASE;
            }
        }
        trim(res);
        return res;
    }
    friend BIG_NR operator*(const BIG_NR &nr1, const BIG_NR &nr2)
    {
        BIG_NR res;
        res.big_nr[0] = nr1.big_nr[0] + nr2.big_nr[0];
        for (int i = 1; i <= nr1.big_nr[0]; ++i)
        {
            int carry{};
            for (int j = 1; j <= nr2.big_nr[0]; ++j)
            {
                const ll cur_elem = res.big_nr[i + j - 1] + carry + (ll)nr1.big_nr[i] * nr2.big_nr[j];
                carry = cur_elem / BASE;
                res.big_nr[i + j - 1] = cur_elem % BASE;
            }
            res.big_nr[i + nr2.big_nr[0]] = carry;
        }
        trim(res);
        return res;
    }
    friend pair<BIG_NR, int> operator/(BIG_NR res, const int nr)
    {
        int carry{};
        for (int i = res.big_nr[0]; i; --i)
        {
            const ll cur_elem = res.big_nr[i] + (ll)carry * BASE;
            res.big_nr[i] = cur_elem / nr;
            carry = cur_elem % nr;
        }
        trim(res);
        return {res, carry};
    }
    bool operator!=(const BIG_NR &nr)
    {
        return !(*this == nr);
    }
    BIG_NR &operator+=(const BIG_NR &nr)
    {
        return *this = *this + nr;
    }
    BIG_NR &operator-=(const BIG_NR &nr)
    {
        return *this = *this - nr;
    }
    BIG_NR &operator*=(const BIG_NR &nr)
    {
        return *this = *this * nr;
    }
    pair<BIG_NR&, int> operator/=(const int nr)
    {
        int rem;
        tie(*this, rem) = *this / nr;
        return {*this, rem};
    }
};


int main()
{
    int x, y;
    ::cin >> x >> y;

    BIG_NR ans(1);
    for (int i = x + 1; i > x + 1 - y; --i)
    {
        ans *= i;
    }
    for (int i = 2; i <= y; ++i)
    {
        ans /= i;
    }
    ::cout << ans;
}

// Answer: C(x + 1, y).
