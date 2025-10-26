#include <iostream>
#include <unordered_set>
using namespace std;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    short n, p, level;
    unordered_set<short> can_pass_levels;
    cin >> n >> p;
    while (p--)
    {
        cin >> level;
        can_pass_levels.emplace(level);
    }
    cin >> p;
    while (p--)
    {
        cin >> level;
        can_pass_levels.emplace(level);
    }
    
    if (can_pass_levels.size() == n)
    {
        cout << "I become the guy.";
    }
    else
    {
        cout << "Oh, my keyboard!";
    }
}