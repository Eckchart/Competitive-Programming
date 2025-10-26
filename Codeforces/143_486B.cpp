#include <iostream>
using namespace std;
bool A[101][101], B[101][101], new_B[101][101];
int cnt_one_line[101], cnt_one_col[101];


int main()
{
    cin.sync_with_stdio(0);

    int m, n;
    cin >> m >> n;

    for (int i = 1; i <= m; ++i)
    {
        for (int j = 1; j <= n; ++j)
        {
            cin >> B[i][j];

            cnt_one_line[i] += B[i][j];
            cnt_one_col[j] += B[i][j];
        }
    }

    for (int i = 1; i <= m; ++i)
    {
        for (int j = 1; j <= n; ++j)
        {
            if (cnt_one_line[i] == n && cnt_one_col[j] == m)
            {
                A[i][j] = 1;
                for (int j2 = 1; j2 <= n; ++j2)
                {
                    new_B[i][j2] = 1;
                }
                for (int i2 = 1; i2 <= m; ++i2)
                {
                    new_B[i2][j] = 1;
                }
            }
        }
    }

    for (int i = 1; i <= m; ++i)
    {
        for (int j = 1; j <= n; ++j)
        {
            if (B[i][j] != new_B[i][j])
            {
                cout << "NO";
                return 0;
            }
        }
    }

    cout << "YES\n";
    for (int i = 1; i <= m; ++i)
    {
        for (int j = 1; j <= n; ++j)
        {
            cout << A[i][j] << " ";
        }
        cout << "\n";
    }
}