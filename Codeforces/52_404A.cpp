#include <iostream>
using namespace std;
char paper[299][299];


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    short n;
    cin >> n;

    for (short i = 0; i < n; ++i)
    {
        cin >> paper[i];
    }

    char diag_char = paper[0][0], non_diag_char = paper[0][1];
    if (diag_char == non_diag_char)
    {
        cout << "NO";
        return 0;
    }

    for (short i = 0; i < n; ++i)
    {
        for (short j = 0; j < n; ++j)
        {
            if (i == j || i + j == n - 1)
            {
                if (paper[i][j] != diag_char)
                {
                    cout << "NO";
                    return 0;
                }
            }
            else if (paper[i][j] != non_diag_char)
            {
                cout << "NO";
                return 0;
            }
        }
    }

    cout << "YES";
}