#include <fstream>
#include <vector>
#include <algorithm>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
const int MAX_NR = 1e6;
int occ[MAX_NR];


int main()
{
    ifstream cin("cmmdc1.in");
    ofstream cout("cmmdc1.out");

    int n, k;
    cin >> n >> k;

    vector<int> nrs(n);
    for (int &nr : nrs)
    {
        cin >> nr;

        ++occ[nr];
    }
    sort(begin(nrs), end(nrs), greater<int>());

    int res_gcd;
    for (int gcd = MAX_NR; gcd >= 1; --gcd)
    {
        int cur_occ = 0;
        for (int j = gcd; j <= MAX_NR && cur_occ < k; j += gcd)
        {
            cur_occ += occ[j];
        }
        if (cur_occ >= k)
        {
            res_gcd = gcd;
            break;
        }
    }

    cout << res_gcd << "\n";
    for (const int &nr : nrs)
    {
        if (nr % res_gcd == 0)
        {
            cout << nr << " ";
            if (--k == 0)
            {
                return 0;
            }
        }
    }
}


// Goddam it, how simple this actually was....