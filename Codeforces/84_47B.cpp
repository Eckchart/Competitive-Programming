#include <iostream>
#include <algorithm>
#include <unordered_map>
#include <vector>
using namespace std;
unordered_map<char, vector<char>> higher_than;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    char coin1, sign, coin2;
    for (short i = 0; i < 3; ++i)
    {
        cin >> coin1 >> sign >> coin2;
        if (sign == '>')
        {
            higher_than[coin2].emplace_back(coin1);
        }
        else
        {
            higher_than[coin1].emplace_back(coin2);
        }
    }

    if (max({higher_than['A'].size(), higher_than['B'].size(), higher_than['C'].size()}) != 2)
    {
        cout << "Impossible";
        return 0;
    }

    char res[3];
    for (const char &coin : {'A', 'B', 'C'})
    {
        res[higher_than[coin].size()] = coin;
    }
    
    for (short i = 2; ~i; --i)
    {
        cout << res[i];
    }
}


// Note: could have also been done via DAGs and topological sorting (see editorial).