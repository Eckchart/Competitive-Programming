#include <iostream>
#include <vector>
using namespace std;
using pii = pair<int, int>;



inline bool is_stans_point(const pii &p, const pii middle_point)
{
    return (p.first > middle_point.first && p.second > middle_point.second)
            || (p.first < middle_point.first && p.second < middle_point.second);
}


inline bool is_ollies_point(const pii &p, const pii &middle_point)
{
    return (p.first > middle_point.first && p.second < middle_point.second)
            || (p.first < middle_point.first && p.second > middle_point.second);
}


int main()
{
    cin.sync_with_stdio(0);

    int n;
    while (cin >> n && n)
    {
        pii middle_point;
        vector<pii> coords;
        for (int i = 0; i < n; ++i)
        {
            pii point;
            cin >> point.first >> point.second;

            if (i == n / 2)
            {
                middle_point = point;
            }
            coords.emplace_back(point);
        }

        int stan_cnt = 0, ollie_cnt = 0;
        for (const pii &point : coords)
        {
            if (is_stans_point(point, middle_point))
            {
                ++stan_cnt;
            }
            else if (is_ollies_point(point, middle_point))
            {
                ++ollie_cnt;
            }
        }

        cout << stan_cnt << " " << ollie_cnt << "\n";
    }
}
