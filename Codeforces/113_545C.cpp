#include <iostream>
#include <algorithm>
#include <cstring>
#include <vector>
using namespace std;
const int MAX_NR_TREES = 1e5;
vector<pair<int, int>> tree;
int n;
int mem[MAX_NR_TREES + 1];


// [a, b] -> first segment;
// [c, d] -> second segment;
// a <= b, c <= d.
inline bool are_not_intersecting(const int &a, const int &b, const int &c, const int &d)
{
    return d < a || c > b;
}


int solve(const int &index, const pair<int, int> &last_occupied_range)
{
    if (index == n)
    {
        return 0;
    }

    // We always take into account the current ranges in our calculations,
    // and this is most important, *always getting the maximum between choosing
    // to fell tree to the left and to the right*, at every step, even if it may
    // not seem like it; e.g. we could have like 3 variables each representing the
    // value which would be returned if we fell to the left, to the right, or didn't
    // fell at all; the 'res' would then be the maximum of these, for the current (recursive)
    // state in our algorithm; thus, it's not hard to see that that is equivalent to just
    // getting the maximum at every possible choice we can make, like we actually do here.
    // Thus, we (actually) *MUST* take every possible choice into account, each having its
    // own restrictions, and then get the optimal requested answer out of that.
    int &res = mem[index];

    if (res != -1)
    {
        return res;
    }

    // if i can fell to left (also have to check the tree to right if it exists (since
    // the point where it is may be contained in the segment of the current tree being
    // cut to the right), otherwise I just don't check it)
    if (are_not_intersecting(last_occupied_range.first, last_occupied_range.second,
                             tree[index].first - tree[index].second, tree[index].first)
        && (index == n - 1 || are_not_intersecting(tree[index].first - tree[index].second, tree[index].first,
                                                   tree[index + 1].first, tree[index + 1].first)))
    {
        res = max(res, 1 + solve(index + 1, {tree[index].first - tree[index].second, tree[index].first}));
    }
    // if i can fell to right (also have to check the tree to right if it exists (since
    // the point where it is may be contained in the segment of the current tree being
    // cut to the right), otherwise I just don't check it)
    if (are_not_intersecting(last_occupied_range.first, last_occupied_range.second,
                             tree[index].first, tree[index].first + tree[index].second)
        && (index == n - 1 || are_not_intersecting(tree[index].first, tree[index].first + tree[index].second,
                                                   tree[index + 1].first, tree[index + 1].first)))
    {
        res = max(res, 1 + solve(index + 1, {tree[index].first, tree[index].first + tree[index].second}));
    }

    // always check if you can get max. by not cutting current tree (since you can always
    // *NOT* cut the current tree, there aren't any restrictions for that).
    res = max(res, solve(index + 1, {tree[index].first, tree[index].first}));
    
    return res;
}


int main()
{
    memset(mem, -1, sizeof mem);
    
    cin.sync_with_stdio(0);

    cin >> n;

    for (int i = 0; i < n; ++i)
    {
        int coord, height;
        cin >> coord >> height;

        tree.push_back({coord, height});
    }

    // -10^9 is an impossible segment value for the beginning of a segment;
    // we don't put something like 0 for the end of a segment, since we may have
    // a case, like in the first example, wherein we may cut a tree, like the first
    // tree, to the left, and its resulting segment's beginning may be <= 0.
    cout << solve(0, {-1e9, -1e9});
}
