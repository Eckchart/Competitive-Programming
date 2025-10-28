#include <iostream>
#include <iomanip>
#include <bitset>
using namespace std;
const int MAX_SIZE = 1e5;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int step, mod;
    while (cin >> step >> mod)
    {
        bitset<MAX_SIZE> nrs;
        nrs[0] = 1;

        int last = 0, cur;
        while (true)
        {
            cur = (last + step) % mod;
            if (nrs[cur] == 1)
            {
                break;
            }
            nrs[cur] = 1;
            last = cur;
        }

        cout << setw(10) << step << setw(10) << mod;
        if (nrs.count() == mod)
        {
            // `Good Choice\n` consumes the first 12 characters (its length),
            // so need to set the width to five more than that (since the problem
            // says the message string should begin at column 25).
            cout << setw(17) << "Good Choice\n\n";
        }
        else
        {
            // `Bad Choice\n` consumes the first 11 characters (its length),
            // so need to set the width to five more than that (since the problem
            // says the message string should begin at column 25).
            cout << setw(16) << "Bad Choice\n\n";
        }
    }
}
