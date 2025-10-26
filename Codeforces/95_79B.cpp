#include <iostream>
#include <bitset>
using namespace std;
using LL = long long;
const int MAX_FIELD_SIZE = 4e4;
char plants[3][10] = {"Carrots", "Kiwis", "Grapes"};
// nr_wastes[i] -> number of waste cells up until line i, *including* line i.
short nr_wastes[MAX_FIELD_SIZE + 1];
bitset<MAX_FIELD_SIZE + 1> is_waste[MAX_FIELD_SIZE + 1];


inline void precalc_wastes(const int &n)
{
    for (int line = 1; line <= n; ++line)
    {
        // More useful to do it like a prefix sum!
        nr_wastes[line] = nr_wastes[line - 1] + is_waste[line].count();
    }
}


int main()
{
    cin.sync_with_stdio(0);

    LL n, m;
    short k, t;
    cin >> n >> m >> k >> t;

    while (k--)
    {
        int a, b;
        cin >> a >> b;
        
        is_waste[a][b] = 1;
    }

    precalc_wastes(n);

    while (t--)
    {
        int i, j;
        cin >> i >> j;
        
        if (is_waste[i][j])
        {
            // Note: if you do 'ios::sync_with_stdio(0); cin.tie(0)', then 'puts'' speed doesn't
            // improve; however, if you do 'cin.sync_with_stdio(0)', then 'puts''s speed improves
            // as well (along with cin's, cout's etc.), I reckon by the same amount as if we would
            // have done the former.
            puts("Waste");
        }
        else
        {
            // I.e., total wastes before this cell (i, j) (which is guaranteed
            // to not be a waste cell because we already checked that).
            short total_wastes = nr_wastes[i - 1];
            
            for (int col = 1; col < j; ++col)
            {
                total_wastes += is_waste[i][col];
            }

            puts(plants[(m * (i - 1) + j - 1 - total_wastes) % 3]);
        }
    }
}
