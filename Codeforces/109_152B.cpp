#include <iostream>
#include <algorithm>
using namespace std;
int n, m;


inline bool is_in_matrix(const int &i, const int &j)
{
    return i >= 1 && i <= n && j >= 1 && j <= m;
}


int main()
{
    cin.sync_with_stdio(0);

    int x_beg, y_beg, k;
    cin >> n >> m >> x_beg >> y_beg;
    cin >> k;

    long long nr_steps = 0;
    while (k--)
    {
        int dx, dy;
        cin >> dx >> dy;

        if (is_in_matrix(x_beg, y_beg))
        {
            int val1, val2;
            if (dx == 0)
            {
                val1 = 1e9;
            }
            else if (dx < 0)
            {
                val1 = (x_beg - 1) / dx;
            }
            else
            {
                val1 = (n - x_beg) / dx;
            }
            if (dy == 0)
            {
                val2 = 1e9;
            }
            else if (dy < 0)
            {
                val2 = (y_beg - 1) / dy;
            }
            else
            {
                val2 = (m - y_beg) / dy;
            }
            
            int nr_moves = min(abs(val1), abs(val2));
            nr_steps += nr_moves;

            x_beg += nr_moves * dx;
            y_beg += nr_moves * dy;
        }
    }

    cout << nr_steps;
}