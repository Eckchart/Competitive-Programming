#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;


int main()
{
    cin.sync_with_stdio(0);

    short t;
    cin >> t;

    while (t--)    
    {
        short n;
        cin >> n;
        
        vector<int> nrs;
        for (short i = 0; i < n; ++i)
        {
            int nr;
            cin >> nr;

            nrs.emplace_back(nr);
        }

        // 0, 1
        bool type1 = 0, type2 = 0;
        for (short i = 0; i < n; ++i)
        {
            bool type;
            cin >> type;

            type1 += !type;
            type2 += type;
        }

        if (is_sorted(begin(nrs), end(nrs)) || type1 + type2 == 2)
        {
            cout << "Yes\n";
        }
        else
        {
            cout << "No\n";
        }
    }
}