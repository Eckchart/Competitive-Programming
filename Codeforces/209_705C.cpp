#include <iostream>
#include <cstdio>
#include <string>
#include <stack>
#include <queue>
#include <deque>
#include <cassert>
#include <set>
#include <map>
#include <unordered_set>
#include <unordered_map>
#include <numeric>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <vector>
#include <list>
#include <forward_list>
#include <array>
#include <cctype>
#include <cstring>
#include <cmath>
#include <complex>
#include <bitset>
#include <climits>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
const int MAX_NOTIF_NR = 3e5;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    
    int n, q;
    cin >> n >> q;

    vector<vector<int>> app(n + 1);
    bitset<MAX_NOTIF_NR + 1> was_read;
    int cur_unread_notifs = 0, last_notif = 0;
    int sure_first_unread_notif = 1;
    while (q--)
    {
        int type;
        cin >> type;

        switch (type)
        {
        case 1:
            static int x;
            cin >> x;
            
            app[x].emplace_back(++last_notif);
            ++cur_unread_notifs;

            break;
        case 2:
            cin >> x;

            for (const int &notif : app[x])
            {
                if (!was_read[notif])
                {
                    was_read[notif] = true;
                    --cur_unread_notifs;
                }
            }
            app[x].clear();
        
            break;

        default:
            static int t;
            cin >> t;

            for (int notif = sure_first_unread_notif; notif <= t; ++notif)
            {
                if (!was_read[notif])
                {
                    was_read[notif] = true;
                    --cur_unread_notifs;
                }
            }
            sure_first_unread_notif = max(sure_first_unread_notif, t + 1);
            
            break;
        }

        cout << cur_unread_notifs << "\n";
    }
}
