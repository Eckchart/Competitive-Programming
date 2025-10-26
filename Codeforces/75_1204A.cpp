#include <iostream>
#include <algorithm>
#include <string>
using namespace std;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    string s;
    cin >> s;
    short len = s.size();
    short nr_zeroes = count(begin(s), end(s), '0');

    bool is_pow_of_2 = false;
    if (nr_zeroes == len - 1)
    {
        is_pow_of_2 = true;
    }

    if (is_pow_of_2)
    {
        cout << len / 2;
    }
    else
    {
        cout << (len + 1) / 2 - (s == "0");
    }
}


// The result is also equal to ceil(log2(s) / log2(4)) (= ceil(log2(s) / 2)),
// (treating 's' as a number in this case, be it in base 2 or 10 or whichever),
// and s = 0 is a special/edge case.
