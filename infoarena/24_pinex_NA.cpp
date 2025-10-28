#include <fstream>
#include <vector>
#include <bitset>
using namespace std;
using LL = long long;
const LL MAX_SIZE = 1E6;
LL res;
// prime[i] = 0, if i is prime, else
// prime[i] = 1, if i is not prime.
bitset<MAX_SIZE + 1> prime;
// It's important for this array's elements to be of type LL, since we have a condition
// in the 'solve()' function that's like 'prime_arr[index] * prime_arr[index] <= B', but
// since B can be bigger than 2^31 - 1, it results that prime_arr's elements also have to
// be of a type larger than an int.
vector<LL> prime_arr = {2};


// *Intuitively*, it's faster if we precalculate, because we're dealing with *tests*, not just
// a single input of a and b, wherein precalculating wouldn't have made a difference (i.e.
// it would have been exactly the same complexity); in this case, say it takes an o(n) time
// to get the primes of b; then, if we don't precalculate, that's going to be an o(n) time
// added to every test case; if we precalculate, then we just do the o(n) thing once, and
// then it's going to reduce the complexity of every test case to some (almost) constant
// value, in this case a value approximately 33.333 (33 thousand) times lower than our
// original n. Of course, this is not going to make much of a difference for small values
// of m, wherein e.g. i think it would have even been a bit faster if we had not precalculated,
// but it doesn't really matter, since the total running time for m small is small enough anyway
// to allow this overhead. if you already knew that, a more important thing to remember is that
// it's all a space-time trade which isn't hard to see is actually worth it, if you think about
// it for a little (basically about the whole fact that the O(n) time operation to get the prime factors
// of b can only be done once (in O(n) time, as well, although probably more precisely O(sqrt(n) + n), but
// that's not that much of a difference) and afterwards "stored", such that for every test case we'll know
// have a *way*-lower, almost-constant complexity to get the prime factors!).
void precalc_prime_arr()
{
    prime[0] = prime[1] = 1;
    for (int i = 2; i * i <= MAX_SIZE; i += 1 + (i != 2))
    {
        if (prime[i] == 0)
        {
            for (int j = i; j <= MAX_SIZE / i; ++j)
            {
                prime[j * i] = 1;
            }
        }
    }

    // Actually get the primes.
    for (int i = 3; i <= MAX_SIZE; i += 2)
    {
        if (!prime[i])
        {
            prime_arr.emplace_back(i);
        }
    }
}


void solve(LL A, LL B)
{
    vector<int> prime_facs;
    prime_facs.reserve(20);

    int index = 0;
    for (; prime_arr[index] * prime_arr[index] <= B; ++index)
    {
        if (B % prime_arr[index] == 0)
        {
            prime_facs.emplace_back(prime_arr[index]);

            while (B % prime_arr[index] == 0)
            {
                B /= prime_arr[index];
            }
        }
    }
    if (B > 1)
    {
        prime_facs.emplace_back(B);
    }

    // If one begins with i = 0 instead, then, we won't actually enter the nested 'for'
    // when i = 0 (i.e. at the very first iteration) (since q & 0 (i.e. q bitwise-AND 0),
    // for any integer q, will never give 1 (not hard to see :) )), in fact, it looks more
    // like if we begin with i from 0, the first subset we choose is simply the empty set,
    // which we don't really care about in this context (not hard to see).
    for (int i = 1; i < (1 << prime_facs.size()); ++i)
    {
        LL cur_product = 1;
        int nr_terms = 0;
        for (int j = 0; j < prime_facs.size(); ++j)
        {
            if ((1 << j) & i)
            {
                cur_product *= prime_facs[j];
                ++nr_terms;
            }
        }

        int sign;
        if (nr_terms % 2 == 0)
        {
            sign = -1;
        }
        else
        {
            sign = 1;
        }

        res += sign * A / cur_product;
    }
}


int main()
{
    precalc_prime_arr();

    ifstream fin("pinex.in");

    LL M;
    fin >> M;

    ofstream fout("pinex.out");
    while (M--)
    {
        LL A, B;
        fin >> A >> B;

        solve(A, B);

        fout << A - res << "\n";
        res = 0;
    }
}


// More "up-to-date" version:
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
const int MAX_SQRT_NR = 1e6;


int main()
{
    bitset<MAX_SQRT_NR + 1> is_prime = move(bitset<MAX_SQRT_NR + 1>{}.set());
    vector<int> primes{2};

    auto eratosthenes = [&]() -> void
    {
        is_prime[0] = is_prime[1] = false;
        for (int j = 4; j <= MAX_SQRT_NR; j += 2)
        {
            is_prime[j] = false;
        }

        int i;
        for (i = 3; i * i <= MAX_SQRT_NR; i += 2)
        {
            if (is_prime[i])
            {
                primes.emplace_back(i);
                for (int j = i * i; j <= MAX_SQRT_NR; j += i)
                {
                    is_prime[j] = false;
                }
            }
        }

        for (i += !(i & 1); i <= MAX_SQRT_NR; i += 2)
        {
            if (is_prime[i])
            {
                primes.emplace_back(i);
            }
        }
    };

    eratosthenes();

    ifstream cin("pinex.in");
    ofstream cout("pinex.out");

    int M;
    cin >> M;

    while (M--)
    {
        ll A, B;
        cin >> A >> B;

        // Get cnt. of numbers <= A, *NON*-coprime with B.
        static auto inc_exc = [&primes](const ll A, ll B) -> ll
        {
            vector<int> prime_divs_B;
            for (const ll prime : primes)
            {
                if (prime * prime > B)
                {
                    break;
                }

                if (B % prime == 0)
                {
                    prime_divs_B.emplace_back(prime);
                    do
                    {
                        B /= prime;
                    } while (B % prime == 0);
                }
            }
            if (B > 1)
            {
                prime_divs_B.emplace_back(B);
            }

            const int omega = prime_divs_B.size();
            ll res{};
            for (int i = 1; i < (1 << omega); ++i)
            {
                ll cur_intersection{1};
                int nr_terms{};
                for (int j = 0; j < omega; ++j)
                {
                    if (i & (1 << j))
                    {
                        cur_intersection *= prime_divs_B[j];
                        ++nr_terms;
                    }
                }

                const int sign = (nr_terms & 1) ? 1 : -1;
                res += sign * A / cur_intersection;
            }

            return res;
        };

        cout << A - inc_exc(A, B) << "\n";
    }
}
*/

// done
