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


inline bool is_vowel(const char chr)
{
    return chr == 'a' || chr == 'e' || chr == 'i' || chr == 'o' || chr == 'u';
}


class SyllableCountEstimator
{
public:
    int estimate(string W)
    {
        const int len = W.size();

        // rule 1 + initialise result
        int res = count_if(begin(W), end(W), is_vowel);
        
        // rule 2
        for (int i = 0; i < len - 1; ++i)
        {
            res -= (W[i] == 'a' && W[i + 1] == 'u') || (W[i] == 'o' && W[i + 1] == 'a') || (W[i] == 'o' && W[i + 1] == 'o');
            if (i < len - 2)
            {
                res -= W[i] == 'i' && W[i + 1] == 'o' && W[i + 2] == 'u';
            }
        }

        // rule 3
        res -= W.back() == 'e';

        // rule 4
        res += len >= 3 && W[len - 1] == 'e' && W[len - 2] == 'l' && !is_vowel(W[len - 3]);

        // rule 5 + return result
        return max(1, res);
    }
};
