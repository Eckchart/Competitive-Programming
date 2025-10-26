#include <fstream>
#include <unordered_map>
#include <cstring>
#include <algorithm>
#include <stack>
using namespace std;
using S = short;
using US = unsigned short;
char words[20000][20];
US nr_words;


inline bool max_comp(const pair<char, US> &elem1, const pair<char, US> &elem2)
{
    return elem1.second < elem2.second;
}


ofstream fout("text.out");
void print_LIS()
{
    // prev[i] -> previous element of the (current) optimal LIS whose (current) letter corresponds
    // to the last letter of the element with index 'i' in the 'words' array.
    unordered_map<US, S> prev;
    // indices[x] -> current index (in the 'words' array) of the word whose last letter is 'x';
    // we only keep these indices for the *optimal* elements having their last letter 'x' in their
    // respective increasing subsequence.
    unordered_map<char, US> indices;
    // dp[c] -> length of the (current) *OPTIMAL* increasing subsequence ending in letter 'c'.
    unordered_map<char, US> dp;

    for (US i = 0; i < nr_words; ++i)
    {
        US len_cur_word = strlen(words[i]);

        // We don't put a condition like 'if dp[words[i][0]] > 0' (i.e.
        // 'if dp[first_letter_of_cur_word] > 0'), because if we would,
        // then that would mean we would only get increasing subsequences
        // whose first element would always be the first word of the given
        // sequence; e.g., consider the following example:
        // 'pu un ze et ta';
        // if we were to put the condition, we'd only get 'pu un', but
        // if we wouldn't, we would indeed get 'ze et ta', and it is not
        // hard to see how and why, *especially* if you work out the example
        // a bit, and thence you'd understand why and *HOW* it'd always work.

        // Doing this to make sure that we would always get the longest / highest /
        // most optimal (I guess) increasing subsequence ending in letter 'x', for the current
        // iteration, since we may encounter multiple increasing subsequences, of length 1 as
        // well, ending in letter 'x', but in the end we need the "optimal" one, in this
        // case the one with the highest number of elements (the longest).
        if (dp[words[i][0]] + 1 > dp[words[i][len_cur_word - 1]])
        {
            dp[words[i][len_cur_word - 1]] = dp[words[i][0]] + 1;
        }
        else
        {
            // We already have a longer increasing sequence ending in this element's
            // last letter, so there's no reason to do anything else with this word anymore.
            continue;
        }

        // We do this if-else, because the default value of (the unordered_map-type entity,) indices[x],
        // for some 'x' fitting in 'indices's key type (unsigned short in this case), is 0, *BUT*,
        // since our 'words' array begins at 0 (and I'm pretty sure this only depends on the 'words'
        // array beginning at 0, and no other array, or unordered_map entity etc.), and *IF* there hasn't
        // been any number assigned to 'indices[words[i][0]]', we can't just assign the index of the
        // previous element of the current word (in the current LIS currently having its last letter equal to
        // the last letter of the current word) to be 0, if this (current) word is currently the only one
        // in the optimal LIS sequence ending at its last letter, because the current's word first letter
        // may not be equal to the word at index 0's last letter, since our indexes begin from 0; this
        // could also be fixed by having our indexes (specifically, only the indexes of 'words', or so) begin
        // at 1, in which case we wouldn't have to check anything (not hard to see why), *but*, since it's not
        // that big of a deal to also fix it if indexes begin at 0, I decided to leave them like that, since,
        // y'know, it's more logical if indexes actually begin at 0 and not 1 (or any other value), from a
        // programming/programmer's standpoint. So, anyway, if we keep indices to begin at 0, one solution
        // is to check if the current LIS ending at the current word's last letter has more than one element
        // (i.e. the condition in the 'if'); if it does, we proceed as usual and assign to prev[index_of_current_element]
        // the previous element in the LIS ending at the current word's last letter; *otherwise*, if the current
        // word is the only one in the LIS ending at its last letter, then the previous element will be -1, which
        // is mostly a sentinel value signifying when to stop; we could have also chosen another value like -2, -3 etc.,
        // or even 'nr_words' + 1 (basically any value which isn't a valid index for 'words', or in the range [0, nr_words),
        // in this case), but there's no reason to complicate ourselves like that for nothing in return, plus this is the
        // most logical choice, since it's the very *first* value which we can use for this purpose (using something
        // like 'nr_words' would be pretty logical too, I guess, but it involves the use of a variable and thus is
        // a tad more complicated and rather cryptic).
        if (dp[words[i][len_cur_word - 1]] > 1)
        {
            prev[i] = indices[words[i][0]];
        }
        else
        {
            prev[i] = -1;
        }

        // This is after we assign 'prev[i]' (because in this case, the
        // order actually matters), for cases like:
        // 'cc cc', i.e. where the last letter of the current word is equal /
        // the same to/as its first letter, I think.
        indices[words[i][len_cur_word - 1]] = i;
    }

    const auto &LIS_len_address = max_element(dp.begin(), dp.end(), max_comp);
    // Figure why it doesn't work using static + ios::app . . . ;(
    // static ofstream fout("text.out", ios::app);
    fout << nr_words - LIS_len_address->second << "\n";

    stack<char*> LIS;
    for (S i = indices[LIS_len_address->first]; i != -1; i = prev[i])
    {
        LIS.emplace(words[i]);
    }
    while (!LIS.empty())
    {
        fout << LIS.top() << "\n";
        LIS.pop();
    }
}


int main()
{
    ifstream fin("text.in");

    // If we did 'while (fin >> words[nr_words++])' instead, we would have
    // got the number of words to be 1 more than the total number of words.
    // Why? Because after the last word is read, the 'fin >> words[nr_words++]'
    // executes one more time, when the reading will return 0, which has a side effect
    // making 'nr_words' 1 more than it should be in this case; it's pretty interesting,
    // to be honest, since if we do it like this, at the moment where the reading will return
    // 0, the stuff *in* the block itself won't execute, since it's only the reading/condition
    // we execute, which returns 0 and stops the 'while' :)
    while (fin >> words[nr_words])
    {
        ++nr_words;
    }

    fout << nr_words << "\n";

    print_LIS();
}


// ID: #1093.