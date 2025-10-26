#include <iostream>
#include <string>
using namespace std;


int main()
{
    cin.sync_with_stdio(0);

    int t;
    cin >> t;

    while (t--)
    {
        string b;
        cin >> b;
        string res;

        for (int i = 0; i < b.size(); i += 2)
        {
            res += b[i];
        }

        cout << res + b.back() << "\n";
    }
}