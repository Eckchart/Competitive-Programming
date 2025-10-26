#include <iostream>
#include <bitset>
#include <string>
using namespace std;
const int MAX_STR_SIZE = 2e5;


int main()
{
    cin.sync_with_stdio(0);

    int t;
    cin >> t;

    while (t--)
    {
        int n, k;
        cin >> n >> k;

        string str;
        cin >> str;

        bitset<MAX_STR_SIZE + 1> is_unavailable;
        int str_len = str.size();
        for (int i = 0; i < str_len; ++i)
        {
            if (str[i] == '1')
            {
                for (int j = i - k; j <= i + k; ++j)
                {
                    if (j >= 0 && j < n)
                    {
                        is_unavailable[j] = 1;
                    }
                }
            }
        }

        int res = 0;
        for (int i = 0; i < str_len; ++i)        
        {
            if (!is_unavailable[i])
            {
                ++res;
                i += k;
            }
        }

        cout << res << "\n";
    }
}