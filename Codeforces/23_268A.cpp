#include <iostream>
#include <vector>
#include <utility>
using namespace std;
int cnt;
vector<pair<int, int>> teams;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n;
    cin >> n;
    teams.reserve(n);
    for (int i = 0; i < n; ++i)
    {
        pair<int, int> team;
        cin >> team.first >> team.second;
        teams.emplace_back(team);
    }

    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j < n; ++j)
        {
            if (j != i && teams[j].second == teams[i].first)
            {
                ++cnt;
            }
        }
    }

    cout << cnt;
}