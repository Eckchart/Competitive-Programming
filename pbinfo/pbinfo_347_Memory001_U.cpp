#include <fstream>
#include <climits>
#include <algorithm>
using namespace std;
using US = unsigned short;
using UL = unsigned long;
using ULL = unsigned long long;
US m, n, i, j;
UL nr;
ULL column_val[1000];


int main()
{
    ifstream fin("memory001.in");

    fin >> m >> n;

    for (i = 0; i < m; ++i)
    {
        for (j = 0; j < n; ++j)
        {
            fin >> nr;
            column_val[j] += nr;
        }
    }

    ofstream fout("memory001.out");
    // min_element('beginning of column_val', 'end of column_val') -> returns
    // pointer to minimum element of array;
    // column_val -> pointer to first element of array;
    // Subtracting them simply gives us the index of the minimum element of column_val,
    // and we need to add 1 to that since it is requested that indexes begin from 1
    // (they begin from 0 in this program).
    fout << min_element(column_val, column_val + n) - column_val + 1;
}


// Note: doing 'ios::sync_with_stdio(0)' consumes too much memory (I reckon),
// so we're not using that; doing 'cin.tie(0)' is fine, though, although I don't
// think it has an "effect" if you haven't written 'ios::sync_with_stdio(0)' before
// it; should research more. !


// ID: #1444.