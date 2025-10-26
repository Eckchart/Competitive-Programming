#include <iostream>
#include <algorithm>
using namespace std;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    
    int n, nrs[100], i = 0;

    cin >> n;
    while (n--)
    {
        cin >> nrs[i++];
    }

    sort(nrs, nrs + i);

    for (int k = 0; k < i; ++k)
    {
        cout << nrs[k] << " ";
    }
}
