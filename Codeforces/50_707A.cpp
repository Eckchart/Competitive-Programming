#include <iostream>
using namespace std;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    short n, m;
    cin >> n >> m;
    bool photo_is_colored = false;
    char color;
    
    for (short i = 0; i < n * m; ++i)
    {
        cin >> color;
        if (color == 'Y' || color == 'M' || color == 'C')
        {
            photo_is_colored = true;
        }
    }

    if (photo_is_colored)
    {
        cout << "#Color";
    }
    else
    {
        cout << "#Black&White";
    }
}