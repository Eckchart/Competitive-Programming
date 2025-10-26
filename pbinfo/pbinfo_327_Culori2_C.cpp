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
ifstream cin("culori2.in");
ofstream cout("culori2.out");


const int BASE = 1e9, NR_DIGS_OF_ELEMS = 9;
const int MAX_NR_OF_ELEMS = 3e2;
class BIG_NR
{
private:
    array<int, MAX_NR_OF_ELEMS + 1> big_nr;

public:
    BIG_NR()
    {
        this->big_nr[0] = 1;
    }
    BIG_NR(const ll small_nr)
    {
        *this = small_nr;
    }
    friend ostream &operator<<(ostream &os, const BIG_NR &nr)
    {
        os << nr.big_nr[nr.big_nr[0]];
        for (int i = nr.big_nr[0] - 1; i; --i)
        {
            os << setw(NR_DIGS_OF_ELEMS) << setfill('0') << nr.big_nr[i];
        }
        return os;
    }
    void trim(BIG_NR &nr)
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
    BIG_NR operator+(const BIG_NR &nr)
    {
        BIG_NR res = *this;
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
    BIG_NR operator-(const BIG_NR &nr)
    {
        BIG_NR res = *this;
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
    BIG_NR operator*(const int nr)
    {
        BIG_NR res = *this;
        for (int i = 1, carry{}; i <= res.big_nr[0] || carry; ++i)
        {
            if (i == res.big_nr[0])
            {
                res.big_nr[++res.big_nr[0]] = 0;
            }
            const ll cur_elem = carry + (ll)res.big_nr[i] * nr;
            res.big_nr[i] = cur_elem % BASE;
            carry = cur_elem / BASE;
        }
        trim(res);
        return res;
    }
    BIG_NR operator*(const BIG_NR &nr)
    {
        BIG_NR res;
        res.big_nr[0] = this->big_nr[0] + res.big_nr[0];
        for (int i = 1; i <= res.big_nr[0]; ++i)
        {
            for (int j = 1, carry{}; j <= nr.big_nr[0] || carry; ++j)
            {
                if (i == res.big_nr[0])
                {
                    res.big_nr[++res.big_nr[0]] = 0;
                }
                const ll cur_elem = carry + res.big_nr[i + j] + (ll)this->big_nr[i] * (j <= nr.big_nr[0] ? nr.big_nr[j] : 0);
                res.big_nr[i + j] = cur_elem % BASE;
                carry = cur_elem / BASE;
            }
        }
        trim(res);
        return res;
    }
    pair<BIG_NR, int> operator/(const int nr)
    {
        BIG_NR res = *this;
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
    BIG_NR &operator+=(const BIG_NR &nr)
    {
        return *this = *this + nr;
    }
    BIG_NR &operator-=(const BIG_NR &nr)
    {
        return *this = *this - nr;
    }
    BIG_NR &operator*=(const int nr)
    {
        return *this = *this * nr;
    }
    BIG_NR &operator*=(const BIG_NR &nr)
    {
        return *this = *this * nr;
    }
    BIG_NR &operator/=(const int nr)
    {
        return *this = (*this / nr).first;
    }
};


int main()
{
    int N;
    ::cin >> N;

    // dp1 - white;
    // dp2 - blue;
    // dp3 - red;
    // dp4 - green;
    // dp5 - yellow.
    array<BIG_NR, 2> dp1, dp2, dp3, dp4, dp5;
    dp1[1] = dp2[1] = dp3[1] = dp3[1] = dp4[1] = dp5[1] = 1;
    for (int i = 1; i + 1 <= N; ++i)
    {
        dp1[(i + 1) & 1] = dp2[(i + 1) & 1] = dp3[(i + 1) & 1] = dp4[(i + 1) & 1] = dp5[(i + 1) & 1] = 0;

        dp2[(i + 1) & 1] += dp1[i & 1];
        dp1[(i + 1) & 1] += dp2[i & 1]; dp3[(i + 1) & 1] += dp2[i & 1];
        dp2[(i + 1) & 1] += dp3[i & 1]; dp4[(i + 1) & 1] += dp3[i & 1];
        dp3[(i + 1) & 1] += dp4[i & 1]; dp5[(i + 1) & 1] += dp4[i & 1];
        dp4[(i + 1) & 1] += dp5[i & 1];
    }

    ::cout << dp1[N & 1] + dp2[N & 1] + dp3[N & 1] + dp4[N & 1] + dp5[N & 1];
}


// ID: #1031.
