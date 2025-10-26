#include <iostream>
#include <vector>
using namespace std;


int main()
{
    cin.sync_with_stdio(0);

    int n;
    cin >> n;
    vector<int> nuts_pos;

    for (int i = 0; i < n; ++i)
    {
        bool nut;
        cin >> nut;

        if (nut)
        {
            nuts_pos.emplace_back(i);
        }
    }

    if (nuts_pos.empty())
    {
        cout << 0;
        return 0;
    }

    long long res = 1;
    for (int i = 1; i < nuts_pos.size(); ++i)
    {
        res *= nuts_pos[i] - nuts_pos[i - 1];
    }

    cout << res;
}