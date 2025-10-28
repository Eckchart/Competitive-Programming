#include <iostream>
#include <string>
#include <vector>
#include <stack>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using pii = pair<int, int>;
using pll = pair<LL, LL>;


inline bool is_op(const char &chr1, const char &chr2)
{
    if (chr1 == '(')
    {
        return chr2 == ')';
    }
    if (chr1 == '{')
    {
        return chr2 == '}';
    }
    if (chr1 == '[')
    {
        return chr2 == ']';
    }
    if (chr1 == '<')
    {
        return chr2 == '>';
    }
    return false;
}


inline bool is_norm(const char &chr)
{
    return chr == '(' || chr == '{' || chr == '[' || chr == '<';
}


int main()
{
    cin.sync_with_stdio(0);

    int T;
    cin >> T;

    for (int i = 1; i <= T; ++i)
    {
        string str;
        cin >> str;
        int len = str.size();

        vector<int> dp(len + 1);
        stack<int> chrs;
        for (int j = len - 1; ~j; --j)
        {
            if (chrs.empty())
            {
                chrs.emplace(j);
            }
            // If 'str[j]' of the form '>', ')'..., and 'str[chrs.top()]' of the form '<', '('...
            // I.e., we have a pair of the form '><', '}{', ')(', ']['.
            // If we enter this, we delete all parentheses thus far (since the stack only keeps
            // reversed parentheses (of the form ']', ')' etc.), and if we have a (reversed)
            // parenthesis on the stack, that means we're waiting to match it, *BUT* if we encountered
            // a non-balanced/-valid set of parentheses, then *ALL* pairs of parentheses which could
            // have contained this set, i.e. the parentheses not yet matched at the position where
            // we encounter the invalid parentheses set, or, simply, the parentheses on the stack,
            // are made *INVALID* as well (not hard to see, and, again, not hard to see that these
            // parentheses are just the ones we haven't matched so far, which we simply keep on a stack)),
            // and we push the current character onto the stack (since it's guaranteed to be a reversed one,
            // and since we should always push reversed characters onto the stack in order to (try to) match
            // them), otherwise we'd get erroneous output for a string like '<><'.
            else if (is_op(str[chrs.top()], str[j]))
            {
                while (!chrs.empty())
                {
                    chrs.pop();
                }
                chrs.emplace(j);
            }
            else if (!is_norm(str[j]))
            {
                chrs.emplace(j);
            }
            // If 'str[j]' and 'str[chrs.top()]' *don't* form a matching pair (like '()', '<>', '{}', etc.),
            // we *do* enter this and 
            else if (!is_op(str[j], str[chrs.top()]))
            {
                while (!chrs.empty())
                {
                    chrs.pop();
                }
            }
            else
            {
                // First term: length of the two matching parentheses,
                // Second term: Length of the adjacent balanced bracket sequence,
                // if it exists, otherwise it should just be 0 (also, not hard to see
                // we don't need to iterate over all the adjacent bracket sequences from
                // chrs.top() to len - 1, since, well, that's what this DP does:
                // it stores previous answers so we needn't iterate every time to find them).
                dp[j] = (chrs.top() - j + 1) + (dp[chrs.top() + 1]);
                chrs.pop();
            }
        }

        // Doing this because the last number of this is 0, because in our algorithm
        // it may occur that we'll access the index 'len' (i.e. 'str.size()') and the
        // value 0 is in fact the only sentinel value (more or less) that is correct for
        // this purpose.
        dp.pop_back();
        cout << "Case " << i << ":\n";
        for (const int cur_pos : dp)
        {
            cout << cur_pos << "\n";
        }
    }
}
