#include "bits/stdc++.h"
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pll = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;
ifstream cin("hn.in");
ofstream cout("hn.out");


class BIG_NR
{
private:
    static const int BASE = 1e9;
    static const int NR_DIGS_OF_ELEMS = 9;
    // Maximum nr. of digits (in base-10) of output is like ~4.346.
    static const int MAX_NR_OF_ELEMS = 6e2;
    array<int, MAX_NR_OF_ELEMS + 1> big_nr{};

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
        for (int i = nr.big_nr[0] - 1; i >= 1; --i)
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
    bool operator==(const ll small_nr)
    {
        static const ll lim = (1ull << 63) - 1;
        ll res_nr = this->big_nr[this->big_nr[0]];
        for (int i = this->big_nr[0] - 1; i >= 1; --i)
        {
            if (res_nr > lim / BASE)
            {
                return false;
            }
            res_nr *= BASE;
            if (res_nr > lim - this->big_nr[i])
            {
                return false;
            }
            res_nr += this->big_nr[i];
        }
        return res_nr == small_nr;
    }
    bool operator==(const BIG_NR &nr)
    {
        if (this->big_nr[0] != nr.big_nr[0])
        {
            return false;
        }
        bool are_equal{true};
        for (int i = 1; i <= this->big_nr[0] && are_equal; are_equal &= this->big_nr[i] == nr.big_nr[i], ++i)
            ;
        return are_equal;
    }
    bool operator!()
    {
        return (*this == 0 ? 1 : 0);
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
            if (i == res.big_nr[0] + 1)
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
        res.big_nr[0] = this->big_nr[0] + nr.big_nr[0];
        for (int i = 1; i <= this->big_nr[0]; ++i)
        {
            for (int j = 1, carry{}; j <= nr.big_nr[0] || carry; ++j)
            {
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
    bool operator!=(const ll small_nr)
    {
        return !(*this == small_nr);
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
    BIG_NR &operator*=(const int nr)
    {
        return *this = *this * nr;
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
    int N;
    ::cin >> N;

    vector<bool> is_prime(N + 1, true);
    vector<int> primes{2};
    primes.reserve(N);
    auto eratosthenes = [&]() -> void
    {
        is_prime[0] = is_prime[1] = false;
        for (int j = 4; j <= N; j += 2)
        {
            is_prime[j] = false;
        }
        int i;
        for (i = 3; i * i <= N; i += 2)
        {
            if (is_prime[i])
            {
                primes.emplace_back(i);
                for (int j = i * i; j <= N; j += i)
                {
                    is_prime[j] = false;
                }
            }
        }
        for (i += !(i & 1); i <= N; i += 2)
        {
            if (is_prime[i])
            {
                primes.emplace_back(i);
            }
        }
    };

    eratosthenes();
    BIG_NR denom = 1;
    vector<pi> prime_fac_denom;
    prime_fac_denom.reserve(N);
    for (const int prime : primes)
    {
        prime_fac_denom.emplace_back(prime, 0);
        for (int q = prime; q <= N; denom *= prime, ++prime_fac_denom.back().second, q *= prime)
            ;
    }
    BIG_NR num;
    for (int i = 1; i <= N; ++i)
    {
        num += (denom / i).first;
    }
    // Simplify fraction.
    for (auto &prime : prime_fac_denom)
    {
        int rem;
        for ( ; prime.second && (rem = (num /= prime.first).second) == 0; denom /= prime.first, --prime.second)
            ;
        if (prime.second)
        {
            num = num * prime.first + rem;
        }
    }

    ::cout << num << "\n" << denom;
}


// ID: #2556.
