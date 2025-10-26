#include <iostream>
#include <vector>
using namespace std;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    short n;
    cin >> n;

    // It's initialised with '{0}' so that we don't
    // use its 0-th index.
    vector<int> place = {0};
    bool is_rated = false;

    for (int i = 0; i < n; ++i)
    {
        short before, after;
        cin >> before >> after;
        if (before != after)
        {
            is_rated = true;
        }
        place.emplace_back(after);
    }
    if (is_rated)
    {
        cout << "rated";
        return 0;
    }

    for (short i = 1; i < n; ++i)
    {
        if (place[i] < place[i + 1])
        {
            cout << "unrated";
            return 0;
        }
    }

    cout << "maybe";
}