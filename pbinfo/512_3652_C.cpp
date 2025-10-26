#include <bits/stdc++.h>
#include <cassert>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pl = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;


int main()
{
    ifstream cin("secvcost.in");
    ofstream cout("secvcost.out");

    int N, M;
    cin >> N >> M;

    // left_border[i] -> first index of the nr. (call it 'a') of the N given, such that 'a' is to the *left*
    // of the nr. at index 'i' (call it 'b') and a > b (and *NOT* '>=' (sent a source where it was modified to be '>=',
    // and that actually gave 0 points, lul));
    // right_border[i] -> first index of the nr. (call it 'a') of the N given, such that 'a' is to the *right*
    // of the nr. at index 'i' (call it 'b') and a > b (and *NOT* '>=' (sent a source where it was modified to be '>=',
    // and that actually gave 0 points, lul)).
    vector<int> nrs(N), left_border(N), right_border(N);
    stack<int> unprocessed_nrs;
    for (int &nr : nrs)
    {
        cin >> nr;
    }
    for (int i = 0; i < N; ++i)
    {
        if (unprocessed_nrs.empty())
        {
            left_border[i] = -1;
        }
        else
        {
            while (!unprocessed_nrs.empty() && nrs[unprocessed_nrs.top()] < nrs[i])
            {
                right_border[unprocessed_nrs.top()] = i;
                unprocessed_nrs.pop();
            }
            left_border[i] = unprocessed_nrs.empty() ? -1 : unprocessed_nrs.top();
        }
        unprocessed_nrs.emplace(i);
    }
    while (!unprocessed_nrs.empty())
    {
        right_border[unprocessed_nrs.top()] = N;
        unprocessed_nrs.pop();
    }

    // cost_pref[i] = sum{P = 0, i}[cost(P)] (cost(P) is just the cost defined in the problem, of a position 'P').
    vector<ll> cost_pref(N);
    cost_pref.front() = (ll)nrs.front() * (right_border[0] - left_border[0] - 1);
    for (int i = 1; i < N; ++i)
    {
        cost_pref[i] = cost_pref[i - 1] + (ll)nrs[i] * (right_border[i] - left_border[i] - 1);
    }

    while (M--)
    {
        int X, Y;
        cin >> X >> Y;
        --X, --Y;

        cout << cost_pref[Y] - (X == 0 ? 0 : cost_pref[X - 1]) << "\n";
    }
}
