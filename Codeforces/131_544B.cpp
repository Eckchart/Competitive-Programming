#include <iostream>
using namespace std;


int main()
{
    cin.sync_with_stdio(0);

    int n, k;
    cin >> n >> k;

    if (k > (n * n + 1) / 2)
    {
        cout << "NO";
    }
    else
    {
        cout << "YES\n";
        
        int cur_nr_islands = 0;
        bool cur_line_pos = 0;
        for (int i = 0; i < n; ++i)
        {
            for (int j = 0; j < n; ++j)
            {
                if (j % 2 == cur_line_pos && cur_nr_islands != k)
                {
                    cout << 'L';
                    ++cur_nr_islands;
                }
                else
                {
                    cout << 'S';
                }
            }
            cur_line_pos ^= 1;
            cout << "\n";
        }
    }
}