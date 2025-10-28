#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
const int &REQ_NR = 23;
bool found_sol;


void do_op(int &sum, const int &nr, const int &op)
{
    switch(op)
    {
    case 0:
        sum += nr;
        break;
    case 1:
        sum -= nr;
        break;

    default:
        sum *= nr;
    }
}


void solve(int sum, const vector<int> &a, const int &cur_op_idx)
{
    if (cur_op_idx == 4)
    {
        if (sum == REQ_NR)
        {
            puts("Possible");
            found_sol = true;
        }

        return;
    }

    int aux = sum;
    for (int op_type = 0; op_type < 3 && !found_sol; ++op_type)
    {
        do_op(sum, a[cur_op_idx + 1], op_type);

        solve(sum, a, cur_op_idx + 1);

        sum = aux;
    }
}


int main()
{
    cin.sync_with_stdio(0);

    vector<int> a(5);
    while (cin >> a[0] >> a[1] >> a[2] >> a[3] >> a[4])
    {
        if (a[0] == 0)
        {
            return 0;
        }

        // Since 'next_permutation' goes through the *lexicographic* permutations
        // of 'a', we need to sort it first, so that it'll "catch" *ALL* the permutations
        // of 'a' (e.g. if 'a' were to have size 3 and be given as {3, 2, 1}, we'd do the
        // usual algorithm after which we'll exit out of the 'do-while', since that's the
        // *last lexicographic* permutation of {1, 2, 3}).
        sort(begin(a), end(a));
        do
        {
            solve(a[0], a, 0);
        } while (next_permutation(begin(a), end(a)) && !found_sol);

        if (!found_sol)
        {
            puts("Impossible");
        }

        found_sol = false;
    }
}
