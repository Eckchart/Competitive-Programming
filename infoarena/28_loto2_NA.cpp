#include <algorithm>
#include <vector>
#include <fstream>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;


int main()
{
    ifstream cin("loto2.in");
    ofstream cout("loto2.out");

    int N;
    cin >> N;
    
    int max_nr = 0;
    vector<int> nrs(N);
    for (int &nr : nrs)
    {
        cin >> nr;

        max_nr = max(max_nr, nr);
    }

    for (int res = max_nr + 1; ; ++res)
    {
        bool ok = 1;
        for (const int nr : nrs)
        {
            if (res % nr == 0)
            {
                ok = 0;
                break;
            }
        }
        if (ok)
        {
            cout << res;
            return 0;
        }
    }
}
