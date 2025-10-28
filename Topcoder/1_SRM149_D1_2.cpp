#include "bits/stdc++.h"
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
#endif
#define cin ::cin
#define cout ::cout


class MessageMess
{
public:
    string restore(vector<string> &dictionary, string &message)
    {
        const int mess_size = message.size();
        // ans[i] = a restoration of the prefix string [0, i], if such a restoration exists for the prefix string.
        vector<string> ans(mess_size);
        // dp[i] = nr. of ways to insert spaces in order to make a *valid* restoration of the prefix string [0, i].
        vector<int> dp(mess_size);
        for (int i = 0; i < mess_size; ++i)
        {
            if (i - 1 >= 0 && dp[i - 1] == 0)
            {
                continue;
            }
            for (const auto &dic_word : dictionary)
            {
                const int wsize = dic_word.size();
                if (i + wsize - 1 >= mess_size)
                {
                    continue;
                }
                if (message.substr(i, wsize) != dic_word)
                {
                    continue;
                }
                if (i - 1 >= 0)
                {
                    // We *need* to keep it to at most 2, since if we don't do this little trick, the nr. of ways
                    // can actually be so large it may overflow int, lol (such a case is in the 'main()' function).
                    dp[i + wsize - 1] = min(2, dp[i + wsize - 1] + dp[i - 1]);
                }
                else
                {
                    // We *need* to keep it to at most 2, since if we don't do this little trick, the nr. of ways
                    // can actually be so large it may overflow int, lol (such a case is in the 'main()' function).
                    dp[i + wsize - 1] = min(2, dp[i + wsize - 1] + 1);
                }
                ans[i + wsize - 1] = (i - 1 >= 0 ? ans[i - 1] + " " : "") + dic_word;
            }
        }
        if (dp[mess_size - 1] == 0)
        {
            return "IMPOSSIBLE!";
        }
        if (dp[mess_size - 1] == 1)
        {
            return ans[mess_size - 1];
        }
        return "AMBIGUOUS!";
    }
};
