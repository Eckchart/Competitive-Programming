#include "bits/stdc++.h"
#include <cassert>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pll = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;
const int MAX_NR_ELEMS(1e6);


int main()
{
    ifstream cin("izi.in");
    ofstream cout("izi.out");

    int T;
    cin >> T;

    vector<int> mars(MAX_NR_ELEMS + 1);
    stack<int> nrs;
    int stk_size{};
    while (T--)
    {
        int query_type;
        cin >> query_type;

        if (query_type == 0)
        {
            int x;
            cin >> x;

            nrs.emplace(x);
            ++stk_size;
        }
        else if (query_type == 1)
        {
            int x, y, add;
            cin >> x >> y >> add;

            mars[y] += add;
            mars[x - 1] -= add;
        }
        else
        {
            nrs.pop();
            mars[stk_size - 1] += mars[stk_size];
            mars[stk_size--] = 0;
        }

        cout << nrs.top() + mars[stk_size] << "\n";
    }
}


// Main idea: Mars' trick (Difference Arrays) for an interval [x, y], BUT, instead of doing:
// 'mars[x] += val, mars[y + 1] -= val' (when adding the value 'val' to every
// element with indices in the interval [x, y]), we do:
// 'mars[y] += val, mars[x - 1] -= val' so that we may do the partial sum part of Mars' trick from
// right to left (in this case, from the top of the stack to the bottom of the stack) **right** as
// we pop the elements from the top of the stack; otherwise, if we'd have to do the partial sum part
// from left to right (from the bottom of the stack to the top of the stack), it wouldn't be possible
// to do so in o(N), for a total complexity of O(N^2), whereas by doing it from right to left,
// we basically do the partial sum part in O(1), for a total complexity of O(N).
