#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
int N, K;


int solve(const int &left, const int &right, const int &cur_ans, const vector<int> &nrs)
{
    // It seems that we needn't any kind of memoisation *solely* because of the
    // second condition, which cuts off a *lot* of unnecessary recursion and
    // calculations, 'K' being very small as well (<= 20).
    if (left >= right || cur_ans > K)
    {
        return cur_ans;
    }

    if (nrs[left] == nrs[right])
    {
        return solve(left + 1, right - 1, cur_ans, nrs);
    }
    else
    {
        return min(solve(left + 1, right, cur_ans + 1, nrs), solve(left, right - 1, cur_ans + 1, nrs));
    }
}


int main()
{
    cin.sync_with_stdio(0);

    int T;
    cin >> T;

    for (int CASE_NR = 1; CASE_NR <= T; ++CASE_NR)
    {
        cin >> N >> K;

        vector<int> nrs(N);
        for (int &nr : nrs)
        {
            cin >> nr;
        }

        int min_insertions = solve(0, N - 1, 0, nrs);

        cout << "Case " << CASE_NR << ": ";
        if (min_insertions == 0)
        {
            cout << "Too easy\n";
        }
        else if (min_insertions > K)
        {
            cout << "Too difficult\n";
        }
        else
        {
            cout << min_insertions << "\n";
        }
    }
}
