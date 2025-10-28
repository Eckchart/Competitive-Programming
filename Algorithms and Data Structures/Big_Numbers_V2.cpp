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


class BigNr
{
private:
    static const int BASE = 1e9;
    static const int NR_DIGS_OF_ELEMS = 9;
    static const int MAX_NR_OF_ELEMS = 5e2;
    array<int, MAX_NR_OF_ELEMS + 1> big_nr{};

public:
    BigNr()
    {
        this->big_nr[this->big_nr[0] = 1] = 0;
    }
    BigNr(const ll small_nr)
    {
        *this = small_nr;
    }
    void convert(const string &nr)
    {
        for (int i = nr.size(); i > 0; i -= 9)
        {
            if (big_nr[big_nr[0]])
            {
                ++big_nr[0];
            }
            if (i < 9)
            {
                big_nr[big_nr[0]] = stoi(nr.substr(0, i));
            }
            else
            {
                big_nr[big_nr[0]] = stoi(nr.substr(i - 9, 9));
            }
        }
    }
    friend ostream &operator<<(ostream &os, const BigNr &nr)
    {
        os << nr.big_nr[nr.big_nr[0]];
        for (int i = nr.big_nr[0] - 1; i >= 1; --i)
        {
            os << setw(NR_DIGS_OF_ELEMS) << setfill('0') << nr.big_nr[i];
        }
        return os;
    }
    friend void trim(BigNr &nr)
    {
        for ( ; nr.big_nr[0] > 1 && nr.big_nr[nr.big_nr[0]] == 0; --nr.big_nr[0])
            ;
    }
    BigNr &operator=(ll small_nr)
    {
        this->big_nr[0] = 0;
        do
        {
            this->big_nr[++this->big_nr[0]] = small_nr % BASE;
        } while (small_nr /= BASE);
        return *this;
    }
    friend bool operator==(const BigNr &nr1, const BigNr &nr2)
    {
        bool are_equal{true};
        for (int i = 0; i <= nr1.big_nr[0] && are_equal; are_equal &= nr1.big_nr[i] == nr2.big_nr[i], ++i)
            ;
        return are_equal;
    }
    inline bool operator!()
    {
        return (*this == 0 ? 1 : 0);
    }
    friend BigNr operator+(BigNr res, const BigNr &nr)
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
    friend BigNr operator-(BigNr res, const BigNr &nr)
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
    friend BigNr operator*(const BigNr &nr1, const BigNr &nr2)
    {
        BigNr res;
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
    friend pair<BigNr, int> operator/(BigNr res, const int nr)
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
    inline bool operator!=(const BigNr &nr)
    {
        return !(*this == nr);
    }
    BigNr &operator+=(const BigNr &nr)
    {
        return *this = *this + nr;
    }
    BigNr &operator-=(const BigNr &nr)
    {
        return *this = *this - nr;
    }
    BigNr &operator*=(const BigNr &nr)
    {
        return *this = *this * nr;
    }
    pair<BigNr&, int> operator/=(const int nr)
    {
        int rem;
        tie(*this, rem) = *this / nr;
        return {*this, rem};
    }
};


int main()
{
    // BigNr z = 1e9 + 3, q = 4;
    BigNr q = 15;
    cerr << q;
}
