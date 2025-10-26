#include <iostream>
#include <algorithm>
#include <string>
using namespace std;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    string nr;
    cin >> nr;
    for (short i = 0; i < nr.size(); ++i)
    {
        nr[i] = min(nr[i] - '0', 9 - nr[i] + '0' + 20 * (nr[i] == '9' && i == 0)) + '0';
    }

    cout << nr;
}