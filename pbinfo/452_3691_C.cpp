#include <bits/stdc++.h>
#include <cassert>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pl = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;
const int MAX_NR = 3e5, M = 1e9 + 7;
ll fact[MAX_NR + 1], mod_inverse[MAX_NR + 1], mod_inverse_fact[MAX_NR + 1];


inline ll mod(const ll a)
{
    return (a % M + M) % M;
}


void precalc()
{
    fact[0] = 1;
    for (int i = 1; i <= MAX_NR; ++i)
    {
        fact[i] = mod(i * fact[i - 1]);
    }
    
    mod_inverse[1] = 1;
    for (int i = 2; i <= MAX_NR; ++i)
    {
        mod_inverse[i] = mod(-(M / i) * mod_inverse[M % i]);
    }

    // Official O(N) (actually O(MAX_NR), but w/e) solution has basically this instead. Pretty cool that there
    // are so many ways of calculating '(q!)^(-1) (mod M)', for 1 <= q <= 'some_number'. I guess that with it, you
    // also don't have to calculate 'q^(-1) (mod M)' (modular inverses), for 1 <= q <= 'some_number', so that may be
    // a plus. Proof for why it works:
    // For q = n (for some 'n'), and if M is prime (if it isn't, and 'n' *is* coprime with 'M' (the modulo), we just
    // calculate it with the Extended Euclidean Algorithm), '(n!)^(-1) (mod M) = (n!)^(M - 2) (mod M)'.
    // For 0 <= q < n, '(q!)^(-1) (mod M)' = '((q + 1)! / (q + 1))^(-1) (mod M)' = '((q + 1)!)^(-1) / (q + 1)^(-1) (mod M)'.
    // Now, what is '1 / ((q + 1)^(-1)) (mod M)'? Well, we know that for any number 'a', 'a * a^(-1)' = '1 (mod M)' (where 'a^(-1)' is
    // the modular multiplicative inverse of 'a', modulo M) => 'a' = '1 / (a^(-1)) (mod M)' (Do ignore the excessive abuse of notation,
    // by the way); therefore, '1 / ((q + 1)^(-1)) (mod M)' = 'q + 1 (mod M)' (which makes total sense, intuitively, at least, and is
    // pretty much trivial to see if you think about it for a second), which means that '((q + 1)!)^(-1) / (q + 1)^(-1) (mod M)' =
    // = '((q + 1)!)^(-1) * (q + 1) (mod M)' = '(q!)^(-1) (mod M)'. Q.E.D.
    /* mod_inverse_fact[MAX_NR] = fast_exp(fact[MAX_NR], M - 2);
     * for (int i = MAX_NR - 1; i >= 0; --i)
     * {
     *     mod_inverse_fact[i] = mod_inverse_fact[i + 1] * 1LL * (i + 1) % M;
     * }
     */
    mod_inverse_fact[0] = 1;
    for (int i = 1; i <= MAX_NR; ++i)
    {
        // *This* identity is quite trivial to prove, btw, so much so that I'm not even
        // writing it here.
        mod_inverse_fact[i] = mod(mod_inverse[i] * mod_inverse_fact[i - 1]);
    }
}


inline ll C(const int n, const int k)
{
    return mod(mod(fact[n] * mod_inverse_fact[k]) * mod_inverse_fact[n - k]);
}


inline ll solve_cur_seg(const int left_pos, const int right_pos, const int nr_left0, const int nr_right0, const int neg_nr)
{
    if (neg_nr)
    {
        //                     n                               k
        return mod(C((nr_left0 + nr_right0 + 1) + (right_pos - left_pos + 1) - 1, nr_left0 + nr_right0 + 1)
               - mod(solve_cur_seg(left_pos, -neg_nr, nr_left0, 0, 0) * solve_cur_seg(-neg_nr, right_pos, nr_right0, 0, 0)));
    }
    // May happen for a case like:
    /*
     * 3
     * 1 -6 2
     * which, I suppose, does respect the problem constraints and specifications, and could
     * thus be given as a valid testcase.
     */
    // This also correctly treats a case like:
    /*
     * 4
     * 1 0 5 3
     * wherein the answer is simply 0, but the problem statement doesn't say anything about
     * the validity of these kinds of cases, so we naturally just take them as possible and
     * valid cases that may be present in the official testcases.
     */
    if (right_pos < left_pos)
    {
        return 0;
    }
    
        /* assert(nr_right0 == 0); */
    //           n                    k
    return C((nr_left0) + (right_pos - left_pos + 1) - 1, nr_left0);
}


int main()
{
    precalc();
    ifstream cin("crescator.in");
    ofstream cout("crescator.out");

    int N;
    cin >> N;

    ll res{1};
    int last_pos{}, nr_left0{}, nr_right0{}, neg_nr{};
    while (N--)
    {
        int nr;
        cin >> nr;

        if (nr > 0)
        {
            if (last_pos)
            {
                res = mod(res * solve_cur_seg(last_pos, nr, nr_left0, nr_right0, neg_nr));

                neg_nr = nr_left0 = nr_right0 = 0;
            }

            last_pos = nr;
        }
        else if (nr == 0)
        {
            ++(neg_nr == 0 ? nr_left0 : nr_right0);
        }
        else
        {
            neg_nr = nr;
        }
    }
        // This is actually false (i.e., 'nr_neg_occ' may be > 1), although, in my opinion,
        // it seems that the problem kind of phrases it as if there can only be *at most*
        // *one* negative number in the *WHOLE* array, but that is not the case. I think it
        // would've been better if they instead phrased it something like: 'between any 2
        // *consecutive* numbers, there can be *at most* 1 negative number.'
        /* assert(nr_neg_occ <= 1); */

    cout << res;
}


// BTW, Time and Space complexity: O(N + MAX_NR).
