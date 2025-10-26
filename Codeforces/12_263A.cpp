#include <iostream>
#include <fstream>
using namespace std;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    
    int elem = 0, x = 0, y;
    
    while (elem != 1)
    {
        cin >> elem;
        ++x;
    }
    if (x % 5 == 0)
    {
        y = x / 5;
        x = 5;
    }
    else
    {
        y = x / 5 + 1;
        x %= 5;
    }

    cout << abs(x - 3) + abs(y - 3);
}
