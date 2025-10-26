#include <iostream>
#include <string>
using namespace std;


int main()
{
    cin.sync_with_stdio(0);

    string a, b;
    cin >> a >> b;
    int len_a = a.size(), len_b = b.size();

    const int &chr_range = len_b - len_a + 1;

    int nr_ones = 0;
    for (int i = 0; i < chr_range; ++i)
    {
        nr_ones += b[i] == '1';
    }

    long long res = 0;
    for (int i = 0; ; ++i)
    {
        if (a[i] == '0')
        {
            res += nr_ones;
        }
        else
        {
            res += chr_range - nr_ones;
        }
        if (i == len_a - 1)
        {
            break;
        }
        if (b[i] == '1')
        {
            --nr_ones;
        }
        if (b[i + chr_range] == '1')
        {
            ++nr_ones;
        }
    }

    cout << res;
}


// Note: see editorial (whose solution has memory complexity O(len_B)) and the following
// submission (which has memory complexity O(1), and it's also what I implemented here):
// https://codeforces.com/contest/608/submission/14948271; the comment explaining this
// approach is: https://codeforces.com/blog/entry/22256?#comment-268456.