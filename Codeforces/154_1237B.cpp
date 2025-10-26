#include <iostream>
#include <stack>
#include <vector>
using namespace std;
using pii = pair<int, int>;


int main()
{
    cin.sync_with_stdio(0);

    int n;
    cin >> n;

    vector<int> time_entry(n + 1);
    vector<pii> range(n + 1, {1, 0});
    int car, last_car;
    cin >> car;
    last_car = car;
    range[car] = {0, 0};
    time_entry[car] = 1;
    
    for (int i = 2; i <= n; ++i)
    {
        cin >> car;

        time_entry[car] = i;
        range[car].second = range[last_car].second + 1;
        last_car = car;
    }

    stack<int> cars;
    int res = 0;
    for (int i = 0; i < n; ++i)
    {
        cin >> car;

        if (cars.empty())
        {
            cars.emplace(car);
        }
        else
        {
            // Not hard to see we don't need to check that 'range[cars.top()].first <= time_entry[car]',
            // because for any car, we have range[car].first >= 0, and for any car, we also have
            // time_entry[car] >= 1 (i.e. the cars are indexed from 1, since that's basically what the entry
            // and exit times mean).
            while (!cars.empty() && time_entry[car] <= range[cars.top()].second)
            {
                ++res;
                cars.pop();
            }
            cars.emplace(car);
        }
    }

    cout << res;
}