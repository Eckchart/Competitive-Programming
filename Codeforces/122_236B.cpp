#include <iostream>
#include <vector>
using namespace std;
const int MOD = 1 << 30;
const int MAX_PRODUCT = 1e6;
vector<int> nr_divs(MAX_PRODUCT + 1, 1);


void precalc_nr_divs()
{
    for (int i = 2; i <= MAX_PRODUCT; ++i)
    {
        for (int j = i; j <= MAX_PRODUCT; j += i)
        {
            ++nr_divs[j];
        }
    }
}


int main()
{
    precalc_nr_divs();
    
    cin.sync_with_stdio(0);

    int a, b, c;
    cin >> a >> b >> c;

    int res = 0;
    for (int i = 1; i <= a; ++i)
    {
        for (int j = 1; j <= b; ++j)
        {
            for (int k = 1; k <= c; ++k)
            {
                res = (res + nr_divs[i * j * k]) % MOD;
            }
        }
    }

    cout << res;
}