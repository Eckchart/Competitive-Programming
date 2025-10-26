#include <iostream>
#include <algorithm>
#include <unordered_set>
using namespace std;


int main()
{
    cin.sync_with_stdio(0);

    short t, n, m;
    cin >> t;

    while (t--)
    {
        cin >> n >> m;
        bool mat[50][50];
        unordered_set<short> line, col;
        
        for (short i = 0; i < n; ++i)
        {
            for (short j = 0; j < m; ++j)
            {
                cin >> mat[i][j];

                if (mat[i][j])
                {
                    if (line.find(i) == end(line))
                    {
                        line.emplace(i);
                    }
                    if (col.find(j) == end(col))
                    {
                        col.emplace(j);
                    }
                }
            }
        }

        cout << (min(n - line.size(), m - col.size()) % 2 ? "Ashish\n" : "Vivek\n");
    }
}


// Note: You could also do a logical OR for every column and line (in O(2 * n * M), I reckon),
// and at the end of every column and line, add the result of the OR-ing into a count for
// unavailable column and lines.