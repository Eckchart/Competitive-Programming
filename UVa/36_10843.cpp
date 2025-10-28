#include <iostream>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
const int M = 2e9 + 11;


int mod_exp(int a, int b, const int &m = M)
{
    int res = 1;
    while (b)
    {
        if (b % 2)
        {
            res = ((LL)res * a) % m;
        }
        a = ((LL)a * a) % M;
        b /= 2;
    }
    return res;
}


int main()
{
    cin.sync_with_stdio(0);

    int N;
    cin >> N;
    int case_nr = 0;
    while (N--)
    {
        int n;
        cin >> n;

        cout << "Case #" << ++case_nr << ": " << mod_exp(n, n - 2) << "\n";
    }
}
