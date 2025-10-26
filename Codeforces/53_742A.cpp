#include <iostream>
using namespace std;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n;
    cin >> n;

    if (n == 0)
    {
        cout << 1;
        return 0;
    }
    switch (n % 4)
    {
    case 0:
        cout << 6; 
        break;
    case 1:
        cout << 8;
        break;
    case 2:
        cout << 4;
        break;
        
    default:
        cout << 2;
    }
}