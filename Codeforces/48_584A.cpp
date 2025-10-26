#include <iostream>
#include <string>
using namespace std;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    short n, t;
    cin >> n >> t;
    if (n == 1 && t == 10)
    {
        cout << -1;
        return 0;
    }

    string nr = to_string(t);
    for (short i = 1; i < n - (t == 10); ++i)
    {
        nr += "0";
    }
    cout << nr;
}