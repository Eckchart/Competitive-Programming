#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;
using LL = long long;
using pll = pair<LL, LL>;


int main()
{
    cin.sync_with_stdio(0);

    int n, r, avg;
    cin >> n >> r >> avg;
    LL min_sum = (LL)n * avg, vanya_sum = 0;

    vector<pll> grades;
    for (int i = 0; i < n; ++i)
    {
        int grade, essay_cost;
        cin >> grade >> essay_cost;

        grades.push_back({essay_cost, grade});
        vanya_sum += grade;
    }

    sort(begin(grades), end(grades));

    LL res_nr_essays = 0;
    for (int i = 0; ; ++i)
    {
        if (min_sum - vanya_sum <= r - grades[i].second)
        {
            res_nr_essays += (min_sum - vanya_sum) * grades[i].first;
            break;
        }
        else
        {
            res_nr_essays += (r - grades[i].second) * grades[i].first;
            vanya_sum += r - grades[i].second;
        }
    }

    cout << res_nr_essays;
}
