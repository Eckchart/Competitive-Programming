#include <iostream>
#include <string>
using namespace std;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    short len;
    string road;
    cin >> len >> road;

    short first_R = 0, last_R = 0, first_L = 0, last_L = 0;
    for (short i = 1; i < len - 1; ++i)
    {
        if (road[i] == 'L')
        {
            if (!last_L)
            {
                last_L = i + 1;
            }
            else
            {
                ++last_L;
            }

            if (!first_L)
            {
                first_L = i + 1;
            }
        }
        if (road[i] == 'R')
        {
            if (!last_R)
            {
                last_R = i + 1;
            }
            else
            {
                ++last_R;
            }
            
            if (!first_R)
            {
                first_R = i + 1;
            }
        }
    }

    if (first_R && first_L)
    {
        cout << first_L << " " << first_L;
    }
    else if (first_R)
    {
        cout << first_R << " " << last_R + 1;
    }
    else
    {
        cout << last_L << " " << first_L - 1;
    }
}