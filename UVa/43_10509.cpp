#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;


inline int pow(const int &nr, int exp)
{
    int res = 1;
    while (exp--)
    {
        res *= nr;
    }
    return res;
}


inline double get_dx(const double &N, const int &a)
{
    // General formula for the Q-th root of this approximation method would be:
    // (N - a^Q) / (Q * a^Q), btw.
    return (N - pow(a, 3)) / (3 * pow(a, 2));
}


int main()
{
    cin.sync_with_stdio(0);

    double N;
    while (cin >> N && N)
    {
        int a = cbrt(N);
        
        cout << setprecision(4) << fixed << a + get_dx(N, a) << "\n";
    }
}