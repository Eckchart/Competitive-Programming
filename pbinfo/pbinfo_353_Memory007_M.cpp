#include <fstream>
#include <bitset>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
const int MAX_DIFF = 7e5;
bitset<MAX_DIFF + 1> is_given_nr;


int main()
{
    ifstream cin("memory007.in");
    ofstream cout("memory007.out");

    int n, m, a, b;
    cin >> n >> m >> a >> b;

    while (n--)
    {
        int nr;
        cin >> nr;

        is_given_nr[nr - a] = true;
    }

    LL res_sum = 0;
    while (m--)
    {
        int pos;
        cin >> pos;
        --pos;

        static int cur_nr = a - 1, cur_nr_pos = -1;
        for (++cur_nr; cur_nr <= b; ++cur_nr)
        {
            if (is_given_nr[cur_nr - a] && ++cur_nr_pos == pos)
            {
                break;
            }
        }
        res_sum += cur_nr;
    }

    cout << res_sum;
}


// ID: #1906.