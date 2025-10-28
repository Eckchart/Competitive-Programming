#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;


bool can_have_cur_min_distance(const int &cur_min_distance, const vector<int> &stalls, const int &N, const int &C)
{
    // 'cnt' begins at 1 because we've already chosen stalls[0].
    int last_chosen_stall = stalls[0], cnt = 1;
    for (int i = 1; i < N; ++i)
    {
        if (stalls[i] - last_chosen_stall >= cur_min_distance)
        {
            last_chosen_stall = stalls[i];
            ++cnt;
        }
    }

    if (cnt >= C)
    {
        return true;
    }
    return false;
}


void b_search(const vector<int> &stalls, const int &N, const int &C)
{
    // Initialising mid with 0, because otherwise it would've probably messed
    // with my second condition and it's better to be sure than... unsure... of
    // what happens (since it's UB otherwise).
    int left = stalls[0], right = stalls[N - 1] - stalls[0], mid = 0;
    int max_min_distance = 0;
    
    // (Regarding second condition) >= and not > because it's not hard to see
    // that max_min_distance will be equal to 'mid', the first time we enter the
    // 'left = mid + 1' case.
    while (left <= right && mid >= max_min_distance)
    {
        mid = left + (right - left) / 2;

        if (can_have_cur_min_distance(mid, stalls, N, C))
        {
            max_min_distance = max(max_min_distance, mid);
            // Search for a higher (/better, i.e. optimise answer as much as possible)
            // (minimum) distance.
            left = mid + 1;
        }
        else
        {
            // Distance >= (current) mid *NOT* possible, thus search for lower one.
            right = mid - 1;
        }
    }

    cout << max_min_distance << "\n";
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    
    int t, N, C;
    cin >> t;

    while (t--)
    {
        cin >> N >> C;
        vector<int> stalls;
        for (int i = 0, stall_pos; i < N; ++i)
        {
            cin >> stall_pos;

            stalls.emplace_back(stall_pos);
        }

        sort(begin(stalls), end(stalls));

        b_search(stalls, N, C);
    }
}
