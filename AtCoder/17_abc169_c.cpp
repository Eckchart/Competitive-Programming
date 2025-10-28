#include <iostream>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
const double &eps = 1e-3;


int main()
{
    cin.sync_with_stdio(0);

    LD A, B;
    cin >> A >> B;

    cout << LL(A * B + eps);
}
