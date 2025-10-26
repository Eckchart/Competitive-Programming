#include <iostream>
#include <cmath>
#include <string>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;


string operator*(const string &str, int times)
{
    string res;
    while (times--)
    {
        res += str;
    }
    return res;
}


int main()
{
    cin.sync_with_stdio(0);

    int t;
    cin >> t;

    while (t--)
    {
        static int n;
        cin >> n;

        int nr_8 = ceil(n / 4.0);
        int nr_9 = n - nr_8;
        cout << string("9") * nr_9 + string("8") * nr_8 + "\n";
    }
}
