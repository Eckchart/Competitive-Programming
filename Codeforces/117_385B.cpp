#include <iostream>
#include <string>
#include <vector>
using namespace std;


int main()
{
    cin.sync_with_stdio(0);

    string str;
    cin >> str;
    int str_len = str.size(), nr_bears = 0;
    vector<pair<int, int>> bear_indices;

    for (int i = 0; i + 3 < str_len; ++i)
    {
        if (str[i] == 'b' && str[i + 1] == 'e' && str[i + 2] == 'a' && str[i + 3] == 'r')
        {
            bear_indices.push_back({i, i + 3});
            ++nr_bears;
            i += 3;
        }
    }

    if (nr_bears == 0)
    {
        cout << 0;
        return 0;
    }

    int res = 0;
    for (int i = 0; i < nr_bears - 1; ++i)
    {
        res += (bear_indices[i].first + 1) * (bear_indices[i + 1].second - bear_indices[i].second);
    }
    res += (bear_indices[nr_bears - 1].first + 1) * (str_len - bear_indices[nr_bears - 1].second);


    cout << res;
}