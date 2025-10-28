#include <iostream>
#include <vector>
using namespace std;
using LL = long long;
const short MAX_SIZE = 5;
LL res;


LL LCM(LL a, LL b)
{
    LL aux_a = a, aux_b = b;

    // Get G.C.D., first (doing it that way).
    while (aux_b != 0)
    {
        const LL aux = aux_b;
        aux_b = aux_a % aux_b;
        aux_a = aux;
    }
    const LL &gcd = aux_a;

    // It's actually pretty important we do it like this so that it doesn't overflow,
    // otherwise, e.g. if we have the largest possible values for a and b (= 2^32), then
    // a * b = 2^32 * 2^32 = 2^64 isn't possible to hold in the long long type, thus
    // overflowing!
    return a / gcd * b;
}


LL vector_LCM(const vector<LL> &nrs)
{
    LL res_LCM = LCM(nrs[0], nrs[1]);

    for (short i = 2; i < nrs.size(); ++i)
    {
        res_LCM = LCM(res_LCM, nrs[i]);
    }

    return res_LCM;
}


// Use classic Inclusion-Exclusion Principle for five sets.
void inc_exc(const LL &a, const LL &d, const LL &m, const LL &n)
{
    // Number of numbers in the interval [n, m];
    const LL &nr_nrs = m - n + 1;

    LL sets[5];
    for (short k = 0; k < 5; ++k)
    {
        sets[k] = a + k * d;
    }

    // The "actual" Inclusion-Exclusion:
    for (short i = 1; i < (1 << MAX_SIZE); ++i)
    {
        short nr_subsets = 0;
        vector<LL> nrs;
        nrs.reserve(MAX_SIZE);

        for (short j = 0; j < MAX_SIZE; ++j)
        {
            if ((1 << j) & i)
            {
                nrs.emplace_back(sets[j]);
                ++nr_subsets;
            }
        }

        short sign;
        if (nr_subsets % 2 == 0)
        {
            sign = -1;
        }
        else
        {
            sign = 1;
        }

        if (nrs.size() >= 2)
        {
            const auto &intersection = vector_LCM(nrs);
            res += sign * (m / intersection - (n - 1) / intersection);
        }
        else
        {
            res += sign * (m / nrs[0] - (n - 1) / nrs[0]);
        }
    }

    cout << nr_nrs - res << "\n";
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    LL t;
    cin >> t;

    while (t--)
    {
        LL n, m, a, d;
        cin >> n >> m >> a >> d;

        inc_exc(a, d, m, n);

        res = 0;
    }
}


// Most of the problem was about the inclusion-exclusion itself,
// which I figured elsewhere, and especially the LCM part, which took
// the place of multiplying every number of the current subset (i.e.
// multiplying some q[i] for 0 <= i < 5 and q = {a, a + d, ..., a + 4d}).
