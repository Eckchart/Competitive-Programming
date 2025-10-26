#include <iostream>
#include <vector>
using namespace std;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, m;
    vector<int> wire;
    cin >> n;
    wire.resize(n + 1);

    for (int i = 1; i <= n; ++i)
    {
        cin >> wire[i];
    }

    cin >> m;
    int wire_nr, bird;
    while (m--)
    {
        cin >> wire_nr >> bird;
        if (wire_nr > 1)
        {
            wire[wire_nr - 1] += bird - 1; 
        }
        if (wire_nr < n)
        {
            wire[wire_nr + 1] += wire[wire_nr] - bird;
        }
        wire[wire_nr] = 0;
    }

    for (int i = 1; i <= n; ++i)
    {
        cout << wire[i] << "\n";
    }
}