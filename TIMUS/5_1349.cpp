#include <iostream>
using namespace std;


int main()
{
    cin.sync_with_stdio(0);

    int n;
    cin >> n;

    if (n > 2 || n == 0)
    {
        cout << "-1";
    }
    else
    {
        if (n == 1)
        {
            cout << "1 2 3";
        }
        else
        {
            cout << "3 4 5";
        }
    }
}
