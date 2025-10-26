#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n;
    cin >> n;
    vector<int> skills[4];
    
    int nr;
    for (int i = 1; i <= n; ++i)
    {
        cin >> nr;
        skills[nr].emplace_back(i);
    }

    cout << min({skills[1].size(), skills[2].size(), skills[3].size()}) << "\n";
    for (int i = 0, j = 0, k = 0;
        i < skills[1].size() && j < skills[2].size() && k < skills[3].size();
        ++i, ++j, ++k)
    {
        cout << skills[1][i] << " " << skills[2][j] << " " << skills[3][k] << "\n";
    }
}