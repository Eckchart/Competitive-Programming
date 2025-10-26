#include <iostream>
#include <bitset>
using namespace std;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n;
    cin >> n;
    int bound = n;
    
    bitset<100001> nrs;
    while (n--)
    {
        int nr;
        cin >> nr;
        nrs[nr] = 1;

        while (bound > 0 && nrs[bound])
        {
            cout << bound-- << " ";
        }
        cout << "\n";
    }
}
