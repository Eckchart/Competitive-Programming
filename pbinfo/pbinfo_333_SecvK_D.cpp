#include <fstream>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
const int MAX_N = 1e5;


int main()
{
    ifstream cin("secvk.in");
    ofstream cout("secvk.out");

    int n, k;
    cin >> n >> k;

    int nrs[MAX_N], pref[MAX_N];
    for (int i = 0; i < n; ++i)
    {
        cin >> nrs[i];

        pref[i] = i == 0 ? nrs[i] : pref[i - 1] + nrs[i];
    }

    int beg = 0, max_sum = pref[k - 1];
    for (int i = 1; i + k - 1 < n; ++i)
    {
        if (pref[i + k - 1] - pref[i - 1] > max_sum)
        {
            max_sum = pref[i + k - 1] - pref[i - 1];
            beg = i;
        }
    }

    for (int i = 0; i < k; ++i)
    {
        cout << nrs[i + beg] << " ";
    }
}


// ID: #134.
