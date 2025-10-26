#include <algorithm>
#include <fstream>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;


int main()
{
    ifstream cin("buldo.in");
    ofstream cout("buldo.out");

    int N;
    cin >> N;

    LL cur_pref = 0;
    int res = 1e9;
    for (int nr_elems = 1; nr_elems <= N; ++nr_elems)
    {
        static int height;
        cin >> height;

        res = min(res, int((cur_pref += height) / nr_elems));
    }

    cout << res;
}


// O(N) solution...
