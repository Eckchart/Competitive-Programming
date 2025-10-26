#include <iostream>
using namespace std;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    
    int n, res = 0;
    bool sure;
    cin >> n;
    while (n--)
    {
        int cur_nr = 0;
        for (int i = 0; i < 3; ++i)
        {
            cin >> sure;
            cur_nr += sure;
        }
        res += cur_nr >= 2;
    }
    cout << res;
}
