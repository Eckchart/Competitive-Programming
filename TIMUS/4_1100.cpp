#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;


inline bool comp(const pair<int, int> &team1, const pair<int, int> &team2)
{
    return team1.second > team2.second;
}


int main()
{
    cin.sync_with_stdio(0);
    
    int N;
    cin >> N;
    vector<pair<int, int>> teams;

    for (int i = 0; i < N; ++i)
    {
        int id, M;
        cin >> id >> M;

        teams.push_back({id, M});
    }

    // You can read the 'Stability' section from https://en.wikipedia.org/wiki/Sorting_algorithm
    // to learn more about stable sorting; basically, it keeps the order of the elements as was
    // given in the input.
    stable_sort(begin(teams), end(teams), comp);

    for (const auto &team : teams)
    {
        cout << team.first << " " << team.second << "\n";
    }
}
