#include <iostream>
#include <bitset>
#include <string>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
const int MAX_LEN = 2e5;
// Pretty cool that we can do `'z' + 1` and stuff like that directly lol.
int cnt1['z' + 1], cnt2['z' + 1];
bitset<MAX_LEN> was_matched;


char get_swapped_case(const char &chr)
{
    return chr < 'a' ? chr + 32 : chr - 32;
}


int main()
{
    cin.sync_with_stdio(0);

    string s, t;
    cin >> s >> t;

    for (const char &chr : s)
    {
        ++cnt1[chr];
    }
    for (const char &chr : t)
    {
        ++cnt2[chr];
    }

    int yay = 0, whoops = 0;
    int len1 = s.size();

    // Need to do it like this because, otherwise, we might use a swapped character
    // to get 'whoops's, but this/these swapped character/s might have actually turned
    // out to contribute to 'yay' later in the string, which is why we must do the 'yay's
    // first, so we can get as "many" as possbile, as is requested in the problem, and *then*,
    // after having made sure we've exhausted all the possible letters for the 'yay's, get as
    // many 'whoops's as possible with the *remaining* letters we've got.
    for (int i = 0; i < len1; ++i)
    {
        if (cnt2[s[i]] > 0)
        {
            ++yay;
            --cnt2[s[i]];
            was_matched[i] = true;
        }
    }
    for (int i = 0; i < len1; ++i)
    {
        if (!was_matched[i] && cnt2[get_swapped_case(s[i])] > 0)
        {
            ++whoops;
            --cnt2[get_swapped_case(s[i])];
            // Not hard to see we don't need to do something like
            // 'was_matched[i] = true' if we enter this 'if', since
            // we won't be using the bitset anywhere else after this.
        }
    }

    cout << yay << " " << whoops;
}
