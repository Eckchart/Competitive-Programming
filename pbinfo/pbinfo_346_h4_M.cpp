#include <iostream>
#include <unordered_map>
#include <algorithm>
#include <string>
using namespace std;
using UL = unsigned long;
unordered_map<string, UL> occ;
UL res;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    string word;
    while (cin >> word)
    {
        sort(word.begin(), word.end());
        res = max(res, ++occ[word]);
    }

    cout << res;
}


// Note: Well, I do get 100 points on this, even if it shows
// the output only when you "manually" exit the program (like
// with ctrl-c or something), but then again, I'm not 100% sure
// how it'd know when to stop otherwise, anyway...

// Note2: Official solution is effectively the same thing.


// ID: #2631.