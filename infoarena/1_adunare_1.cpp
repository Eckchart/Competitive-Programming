#include <iostream>
#include <fstream>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;


int main()
{
    ifstream cin("adunare.in");
    ofstream cout("adunare.out");

    LL a, b;
    cin >> a >> b;

    cout << a + b;
}