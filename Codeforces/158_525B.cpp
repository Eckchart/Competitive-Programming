#include <iostream>
#include <cstring>
using namespace std;
using pii = pair<int, int>;
const int MAX_LEN = 2e5;
int freq_pos[MAX_LEN + 1];
// '+ 2' (and not '+ 1') because we're reading it like a null-terminated array
// (and not just an array of 'char's).
char s[MAX_LEN + 2];


int main()
{
    cin.sync_with_stdio(0);

    int m;
    cin >> (s + 1) >> m;
    int len_str = strlen(s + 1);

    while (m--)
    {
        int a;
        cin >> a;
        ++freq_pos[a];
        ++freq_pos[len_str - a + 1];
    }
    for (int i = 2; i <= len_str / 2; ++i)
    {
        freq_pos[i] += freq_pos[i - 1];
        freq_pos[len_str - i + 1] += freq_pos[len_str - i + 2];
    }

    // '+ 2' (and not '+ 1') because we're reading it like a null-terminated array
    // (and not just an array of 'char's).
    // Note: it's not too hard to see that if the length of 's' is odd, and say we note
    // its length by 'q', then the character on the (q + 1) / 2 position (indexing beginning
    // from 1) won't ever be changed (like to another position or anything like that);
    // in our algorithm we actually won't "touch" that character because of what I've said above
    // (its position won't ever change, and in our algorithm, we only assign new characters to positions
    // that were changed, i.e. we kind of reverse and swap the characters, only it's O(n / 2) in total,
    // instead of some naive O(n^2)). It's all fine though, since before the algorithm, we make the
    // resulting string and the given string equal, thus in the algorithm only changing the characters
    // /positions which need to be changed).
    char res[MAX_LEN + 2];
    for (int i = 1; i <= len_str; ++i)
    {
        res[i] = s[i];
    }
    res[len_str + 1] = '\0';

    for (int i = 1; i <= len_str / 2;)
    {
        if (freq_pos[i] % 2 == 0)
        {
            res[i] = s[i];
            res[len_str - i + 1] = s[len_str - i + 1];
            ++i;
            continue;
        }

        int cur_beg = i;
        for (; i <= len_str / 2 && freq_pos[i] == freq_pos[cur_beg]; ++i)
        {
            res[i] = s[len_str - i + 1];
            res[len_str - i + 1] = s[i];
        }
    }

    cout << (res + 1);
}
