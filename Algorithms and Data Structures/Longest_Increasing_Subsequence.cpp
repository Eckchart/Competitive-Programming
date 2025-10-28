// Algorithm for generating the *L*ongest *I*ncreasing *S*ubarray (i.e.
// longest increasing *non-contiguous* subsequence) of a given array.


///////////////////////////////////////////////////////////////////////////////////

// DYNAMIC PROGRAMMING O(N^2) TIME, O(N) *EXTRA* SPACE, O(2 * N) TOTAL SPACE

///////////////////////////////////////////////////////////////////////////////////


#include <algorithm>
#include <iostream>
#include <vector>
#include <stack>
using namespace std;
using US = unsigned short;
using UL = unsigned long;
US n;
vector<UL> nrs;


int main()
{
    cin >> n;
    vector<US> dp(n, 1);
    nrs.reserve(n);

    for (US i = 0; i < n; ++i)
    {
        cin >> nrs[i];
    }

    // Getting the (maximum) length.
    for (US i = 1; i < n; ++i)
    {
        for (US j = 0; j < i; ++j)
        {
            // See https://cp-algorithms.com/sequences/longest_increasing_subsequence.html#toc-tgt-1
            // for more on this; the idea is basically that, if we're at some position i, and iterating
            // over the positions [0, i - 1], we find an element < than the element at position i, then
            // the current LIS that ends at position i has length max(LIS[i], LIS[j] + 1), where LIS[i]
            // signifies the LIS ending at position i (inclusive); so the first argument of the max is just
            // making sure we won't be getting a value lower than what we currently have, it doesn't matter
            // much, we could have also just done 'if (nrs[j] < nrs[i] && dp[i] < dp[j] + 1)'; what matters
            // is the second part which means that the LIS ending at position j PLUS the element at index 'i'
            // (that's what the '(+) 1' stands for) itself are of higher length than the current length of the
            // LIS ending at position i.
            if (nrs[j] < nrs[i])
            {
                dp[i] = max(dp[i], US(dp[j] + 1));
            }
        }
    }

    US max_len = *max_element(begin(dp), end(dp));
    // Displaying the (maximum) length.
    cout << max_len << "\n";

    // Restoring the subarray (from its last element to its first).
    stack<UL> LIS;
    for (US i = n - 1, cur_len = max_len; cur_len != 0; --i)
    {
        if (dp[i] == cur_len)
        {
            --cur_len;
            LIS.emplace(nrs[i]);
        }
    }

    // Displaying the subarray.
    while (!LIS.empty())
    {
        cout << LIS.top() << " ";
        LIS.pop();
    }
}


///////////////////////////////////////////////////////////////////////////////////

// O(N * LOG2(N)) TIME DYNAMIC PROGRAMMING + BINARY SEARCH SOLUTION:

///////////////////////////////////////////////////////////////////////////////////


#include <iostream>
#include <unordered_map>
#include <vector>
#include <climits>
#include <stack>
#include <algorithm>
using namespace std;
using L = long;
using UL = unsigned long;
const L INF = LONG_MAX;
UL N;
vector<L> nrs;


int main()
{
    cin >> N;
    nrs.reserve(N);
    for (UL i = 0; i < N; ++i)
    {
        cin >> nrs[i];
    }
 
    // dp[i] = lowest possible element (of the 'nrs' array) at which an IS
    // of length 'i' *STOPS*, i.e. the last, lowest possible, element of the
    // given numbers, of an IS of length 'i'.
    vector<L> dp(N + 1, INF);
    // Keeps the indices of the current (non-INF, obvs) elements of 'dp' (i.e. their
    // indices in the array 'nrs', not 'dp'), which we will update at every step
    // (i.e. iteration) as we update 'dp' and the rest.
    // Note: See https://stackoverflow.com/questions/6234891, for why we don't need to make
    // this e.g. a vector and (manually/explicitly) initialise all its values (in the range
    // [0, N), at least) with 0; basically any key (that fits in the type given for the key,
    // obviously) always has its corresponding value set to 0 by default, even if you never
    // accessed that key or did anything with it beforehand.
    unordered_map<L, L> indices;
    // prev[i] = previous element of the *OPTIMAL* LIS ending at element with index 'i' (in the
    // array 'nrs', that is).
    unordered_map<UL, L> prev_elem_of_LIS;

    dp[0] = -INF;
    // For when j = 1; also see below lines where we update 'prev' and 'indices'.
    // If we get to this key-value, then (I'm pretty sure :D ) this just means
    // the sequence ended (if taken from right to left, that is, or, if taken from the highest
    // element to the lowest one) (wherever was its beginning index/element); this value
    // is not included in the end sequence or anything, it's more like a sentinel value (for
    // when to stop), really.
    // Note: Letting this equal 0 makes it not work for when the very first
    // element of the initial given sequence (i.e. nrs[0]) is part of the final
    // LIS (it will always be the first element of the lIS, if I'm not wrong);
    // so this is a better sentinel value, since the 'nrs' array has no element
    // corresponding to index -1 (and can't have, anyway).
    indices[-INF] = -1;
    for (UL i = 0; i < N; ++i)
    {
        // Basically, get, by binary search, the first index in the 'dp' array
        // whose value is (strictly) higher than nrs[i], such that we may get
        // in the end the array 'dp' to be sorted. We basically only check this
        // exact index because:
        // Call 'i' the value of the first index (in the 'dp' array) whose value is strictly
        // greater than nrs[i], then i + 1 will be the second such value, i - 1 the last
        // value which is <= nrs[i], etc.
        // For elements to the left of 'i' (excluding 'i'), we'll only have values
        // lower than nrs[i], so the second condition of the 'if' will never hold;
        // For elements to the right of 'i' (excluding 'i'), they will all be greater
        // than nrs[i], so the first condition of the 'if' will never hold; additionally,
        // it doesn't make much sense to check any value (strictly) past 'i' since in that
        // case we would get values of 'INF' between values of non-INF in the 'dp' array
        // which would "ruin" what the 'dp' array should be for.
        // So, in short, it just wouldn't make sense to check a value at any other index
        // than this one.
        UL j = upper_bound(dp.begin(), dp.end(), nrs[i]) - dp.begin();
        // Some other reason why the second condition even exists is that, say you have
        // something like -INF 2 5 INF INF INF..., and current nrs[i] is 10; for the betterment
        // of the argument say you are at j = 2, i.e. dp[j] = 5, and we don't have the second
        // condition in our 'if' (in reality, we'd stop at j = 1, dp[j] = 2, but it's really
        // the same logic as with j = 2, only a bit easier to understand); *sure*, we could just
        // place 10 in the place of 5, and only have an LIS of length 2, but why do that when you
        // could just place it right after 5 and get an LIS of length 3, so that's pretty much it,
        // I guess.
        // The first condition is quite obvious I'd say, since you're just checking if you're getting
        // an actual increasing subsequence as requested, and for the second condition, well, since
        // you're always looking to maximise the LIS' length, it's better if every number is as low
        // as possible, since we might get another number which could be added to a sequence of lowest
        // possible (so far) numbers that form an LIS, but couldn't be added to a sequence of higher
        // numbers that still form an LIS.
        if (dp[j - 1] < nrs[i] && nrs[i] < dp[j])
        {
            dp[j] = nrs[i];
            
            // The order between these two doesn't matter, by the way.
            prev_elem_of_LIS[i] = indices[dp[j - 1]];
            indices[dp[j]] = i;
        }
    }

PRINT_LEN:
    // The LIS (answer) will be the last index in the 'dp' array whose value isn't INF.
    UL index_last_elem = lower_bound(begin(dp), end(dp), INF) - begin(dp) - 1;
    cout << index_last_elem << "\n";
    
PRINT_LIS:
    stack<UL> LIS;
    for (L i = indices[dp[index_last_elem]]; i != -1; i = prev_elem_of_LIS[i])
    {
        LIS.emplace(nrs[i]);
    }
    while (!LIS.empty())
    {
        cout << LIS.top();
        LIS.pop();
    }
}
