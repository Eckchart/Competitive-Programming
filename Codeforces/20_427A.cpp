#include <iostream>
using namespace std;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    
    int n, officers = 0, crimes = 0, nr;
    cin >> n;

    while (n--)
    {
        cin >> nr;
        if (nr == -1)
        {
            if (officers == 0)
            {
                ++crimes;
            }
            else
            {
                --officers;
            }
        }
        else
        {
            officers += nr;
        }
    }

    cout << crimes;
}