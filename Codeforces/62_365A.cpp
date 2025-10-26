#include <iostream>
#include <string>
#include <unordered_map>
using namespace std;


bool is_fine(const short &k, unordered_map<short, bool> &digits)
{
    for (short i = 0; i <= k; ++i)
    {
        if (digits[i] != 1)
        {
            return false;
        }
    }
    return true;
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    unordered_map<short, bool> digits;
    int n, k, nr_good = 0;
    string nr;
    cin >> n >> k;

    while (n--)
    {
        cin >> nr;
        for (short i = 0; i < nr.size(); ++i)
        {
            if (nr[i] - '0' <= k)
            {
                digits[nr[i] - '0'] = 1;
            }
        }

        if (is_fine(k, digits))
        {
            ++nr_good;
        }

        digits.clear();
    }

    cout << nr_good;
}