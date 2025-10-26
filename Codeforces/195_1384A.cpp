#include <iostream>
#include <string>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;


inline char switched(const char &chr)
{
    // If 'chr' is 'a', it returns 'b', else if 'chr' is 'b', it returns 'a'.
    return 195 - chr;
}


int main()
{
    cin.sync_with_stdio(0);

    int t;
    cin >> t;

    while (t--)
    {
        int n;
        cin >> n;
        
        string last_str(51, 'a');
        cout << last_str << "\n";
        while (n--)
        {
            int nr;
            cin >> nr;

            string cur_str(last_str);
            cur_str[nr] = switched(cur_str[nr]);

            cout << cur_str << "\n";
            last_str = cur_str;
        }
    }
}
