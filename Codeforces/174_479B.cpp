#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using pii = pair<int, int>;
using pll = pair<LL, LL>;


int main()
{
    cin.sync_with_stdio(0);

    int n, k;
    cin >> n >> k;

    vector<int> heights;
    for (int i = 0; i < n; ++i)
    {
        int height;
        cin >> height;

        heights.emplace_back(height);
    }

    vector<pii> moves;
    while (k--)
    {
        auto _max = max_element(begin(heights), end(heights));
        auto _min = min_element(begin(heights), end(heights));
        pair<pii, pii> max_min = {{*_max, _max - begin(heights)}, {*_min, _min - begin(heights)}};
        
        if (max_min.first.first - max_min.second.first <= 1)
        {
            break;
        }
        --heights[max_min.first.second];
        ++heights[max_min.second.second];
        moves.push_back({max_min.first.second + 1, max_min.second.second + 1});
    }

    cout << *max_element(begin(heights), end(heights)) - *min_element(begin(heights), end(heights)) << " ";
    cout << moves.size() << "\n";
    for (const pii &move : moves)
    {
        cout << move.first << " " << move.second << "\n";
    }
}