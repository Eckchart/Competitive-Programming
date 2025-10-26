#include <iostream>
using namespace std;
int n, h;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    cin >> n >> h;
    
    int width = n, pers_height;
    while (n--)
    {
        cin >> pers_height;
        width += pers_height > h;
    }

    cout << width;
}
