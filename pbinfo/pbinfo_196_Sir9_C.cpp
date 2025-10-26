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
ifstream cin("sir9.in");
ofstream cout("sir9.out");
const int M = 20173333;


int main()
{
    int P;
    ::cin >> P;

    if (P == 1)
    {
        int N, U;
        ::cin >> N >> U;

        auto fact = [](const int a) -> ll
        {
            ll res{1};
            for (int i = 2; i <= a; ++i)
            {
                res = (res * i) % M;
            }
            return res;
        };

        auto mod_inv = [](ll a, int b) -> ll
        {
            ll res{1};
            while (b)
            {
                if (b & 1)
                {
                    res = (res * a) % M;
                }
                a = (a * a) % M;
                b >>= 1;
            };
            return res;
        };

        auto C = [&](const int n, const int k) -> ll
        {
                /* assert(n >= k); */
            return ((fact(n) * mod_inv(fact(n - k), M - 2)) % M * mod_inv(fact(k), M - 2)) % M;
        };

        ::cout << C(N - U + U - 1, N - U);  // Stars and bars!!!
    }
    else
    {
        int N, R;
        ::cin >> N >> R;

        // dp[i] = nr. of solutions having total nr. of numbers = i, each nr. having *maximum* multiplicity = R (and obivously, each nr.
        // being at most equal to 'i').
        vector<ll> dp(N + 1);
        // For dp[0], respecting the definition of the dp that we described above, there is only one solution: the empty set
        // (representing the fact that there is no solution, basically ;p).
        // For dp[1], the formula in the 'for' block doesn't work, bcz. dp[1] = dp[0], but, with our formula, we have instead that dp[1] = 2 * dp[0], so we
        // have to set its value manually.
        dp[0] = dp[1] = 1;
        for (int i = 2; i <= N; ++i)
        {
            // How I actually came up with this form of the dp:
            // Obviously the min. position a nr. 'q' can appear at is 'q' (indexing from 1);
            // so whenever we are at position 'q', we try to see how much we can extend (i.e. how much we can repeat)
            // the current number 'q' (we'll be able to have at most min(R, N - q + 1) instances of this number), and
            // for every time we extend the nr., we add at that index the previous value of the dp, i.e. dp[q - 1],
            // and that doesn't actually interfere with the current nr. ('q'), since dp[q - 1] only considers nrs.
            // in the range [1, q - 1] (since it would be impossible anyway to have a nr. = q in the sequence at an
            // index < q (indexing from 1)). So, in the end, it looks smthn like:
            // dp[i] += dp[q - 1], q <= i < q + R, with base case dp[0] = 1 (well, and also dp[1] = 1, but that's rather for smthn else).
            // That forward/push dp may be transformed into backward/pull dp as follows:
            // dp[i] = dp[i - 1] + dp[i - 2] + ... + dp[i - R], from which it results that
            // dp[i] = (dp[i - 1]) + (dp[i - 1] - dp[i - R - 1]), 2 <= i <= N.
            // There's also another similar explanation, with which maybe you'll understand the dp better or smthn (*I do reckon that this
            // explanation is actually much more "correct"/logical!!!*):
            // Let's begin with the claim that the base case for the dp is dp[0] = 1 (empty set), and the recurrence relation is:
            // dp[i] = dp[i - 1] + dp[i - 2] + ... + dp[i - R], (and the answer will be 'dp[N]') and let's explain why these are correct:
            // First off, because the dynamic programming method is how it is, the values dp[i - 1], dp[i - 2], ..., dp[i - R], dp[i - R - 1], ..., dp[0]
            // are considered to be the *CORRECT* answers to the problem for the inputs 'i - 1', 'i - 2', ..., 'i - R', ..., '1'.
            // Now, let's consider what 'dp[i - 1]' means and why we're adding it to 'dp[i]': it means that, we extend *ALL* of the *VALID* sequences of length 'i - 1' (i.e., dp[i - 1])
            // with exactly 1 number; now, what is that number exactly? It actually doesn't matter! We just take the last number (call it 'p') of the respective/considered
            // *VALID* sequence of length 'i - 1', and extend the respective/considered sequence with 'p + 1', which we obviously *CAN* do. For dp[i - 2],
            // it's basically the same thing, as well: We consider all *VALID* sequences of length 'i - 2' (i.e., dp[i - 2]), and extend that with 2 numbers, both equal
            // to the last number (call it 'p') of the respective/considered *VALID* sequence of length 'i - 2': 'p + 1', which, again, we *CAN* do, given that 'R >= 2', of course.
            // And we keep "considering" like this *VALID* sequences of lengths 'i - 3', 'i - 4', ..., 'i - R', extending / appending to them nrs. equal to the last nr. of the
            // considered *VALID* sequence + 1, but *OBVIOUSLY* such that the multiplicity of the appended nrs. *DOES NOT* exceed (i.e. is less-than-or-equal-to) 'R' (this is why
            // we eventually stop at 'dp[i - R]': 'dp[i - R - 1]' would entail appending 'R + 1' nrs. equal to the last nr. of the considered *VALID* sequence of length 'i - R - 1' + 1,
            // but that would *NOT* make a valid sequence, since we'd have a number with multiplicity strictly greater than 'R', whereas it is requested by the problem that the multiplicity
            // of *ANY* number of a *VALID* sequence be '<= R').
            dp[i] = (2 * dp[i - 1] - (i - R - 1 >= 0 ? dp[i - R - 1] : 0) + M) % M;
        }

        ::cout << dp[N];
    }
}
