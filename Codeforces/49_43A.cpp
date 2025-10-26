#include <iostream>
#include <unordered_map>
#include <string>
using namespace std;
unordered_map<string, short> goals;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    short n;
    cin >> n;
    while (n--)
    {
        string team;
        cin >> team;
        ++goals[team];
    }
    
    short max_nr_goals = 0;
    string res_team;
    for (const pair<string, short> &team : goals)
    {
        if (team.second > max_nr_goals)
        {
            max_nr_goals = team.second;
            res_team = team.first;
        }
    }

    cout << res_team;
}