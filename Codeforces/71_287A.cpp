#include <iostream>
using namespace std;
char square[4][4];


bool chr(short x, short y)
{
    return square[x][y] == '#';
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    for (short i = 0; i < 4; ++i)
    {
        cin >> square[i];
    }

    for (short i = 0; i < 3; ++i)
    {
        for (short j = 0; j < 3; ++j)
        {
            if (chr(i, j) + chr(i, j + 1) + chr(i + 1, j) + chr(i + 1, j + 1) != 2)
            {
                cout << "YES";
                return 0;
            }
        }
    }

    cout << "NO";
}