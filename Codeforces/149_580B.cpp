#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
using pii = pair<int, int>;


int main()
{
    cin.sync_with_stdio(0);

    int n, d;
    cin >> n >> d;

    vector<pii> friends;
    for (int i = 0; i < n; ++i)
    {
        pii _friend;
        cin >> _friend.first >> _friend.second;

        friends.emplace_back(_friend);
    }

    sort(begin(friends), end(friends), greater<pii>());

    // Two Pointers.
    int cur_beg = 0, cur_end = 0;
    long long res_sum = 0, sum_cur_seq = 0;

    while (true)
    {
        while (cur_end < n && friends[cur_beg].first - friends[cur_end].first < d)
        {
            sum_cur_seq += friends[cur_end++].second;
        }

        res_sum = max(res_sum, sum_cur_seq);
        if (cur_end == n)
        {
            break;
        }

        do
        {
            sum_cur_seq -= friends[cur_beg++].second;
        } while (cur_beg < cur_end && friends[cur_beg].first - friends[cur_end].first >= d);
    }

    cout << res_sum;
}
