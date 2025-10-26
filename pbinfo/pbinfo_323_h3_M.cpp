#include <iostream>
#include <algorithm>
#include <unordered_map>
using namespace std;
using UL = unsigned long;
UL n;
UL max_len, v[1000001];
unordered_map<UL, bool> occ;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    cin >> n;
    for (UL i = 0; i < n; ++i)
    {
        cin >> v[i];
    }

    UL i, j;  // (the) two pointers
    for (i = 0, j = 0; j < n; ++j)
    {
        if (occ[v[j]] == 1)
        {
            // update max len if found a dupe
            max_len = max(max_len, j - i);
            while (v[i] != v[j])
            {
                // increment 'i' (i.e. delete elements of
                // current sequence), and mark that
                // we haven't encountered them.
                occ[v[i++]] = 0;
            }
            // v[i] will be equal to v[j] by this point, so gotta eliminate that, too,
            // but its occurrence is still 1! (since it's literally the value of the
            // end of the current sequence).
            ++i;
        }
        else
        {
            occ[v[j]] = 1;
        }
    }
    
    // j will be equal to n by this point, so we needn't
    // actually do 'j - i + 1', but just 'j - i'.
    cout << max(max_len, j - i);
}


// ID: #2629.