#include <iostream>
#include <string>
#include <numeric>
using namespace std;
int freq[150];


int op(const int &a, const int &b)
{
    return a + (b % 2);
}


int main()
{
    cin.sync_with_stdio(0);

    string s;
    cin >> s;
    int len_str = s.size();

    for (int i = 0; i < len_str; ++i)
    {
        ++freq[s[i]];
    }

    // Even frequencies basically don't "contribute" to anything in deciding which of first
    // or second will win (but, as a special case, if we only have even frequencies, then
    // first wins because... he goes first).
    int sum_odd_freqs = accumulate(begin(freq) + 'a', begin(freq) + 'z' + 1, 0, op);
    if (sum_odd_freqs == 0)
    {
        cout << "First";
        return 0;
    }

    cout << (sum_odd_freqs % 2 ? "First" : "Second");
}
