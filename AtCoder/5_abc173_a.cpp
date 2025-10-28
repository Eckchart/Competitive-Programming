#include <iostream>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
const int BILL = 1e3;


int main()
{
    cin.sync_with_stdio(0);

    int N;
    cin >> N;

    cout << (BILL - N % BILL) % BILL;
}
