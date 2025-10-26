#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    bool ok = true;
    short n, top;
    vector<bool> avail(7, 1);
    short a, b;
    cin >> n >> top >> a >> b;
    short bot, last_bot = 7 - top;

    while (--n)
    {
        cin >> a >> b;

        if (ok)
        {
            avail[a] = avail[b] = avail[7 - a] = avail[7 - b] = 0;

            for (int i = 1; i <= 6; ++i)
            {
                if (avail[i])
                {
                    bot = i;
                    fill(avail.begin() + 1, avail.end(), 1);
                    break;
                }
            }
            if (bot != last_bot && bot != 7 - last_bot)
            {
                ok = false;
            }

            last_bot = bot;
        }            
    }

    if (ok)
    {
        cout << "YES";
    }
    else
    {
        cout << "NO";
    }
}
