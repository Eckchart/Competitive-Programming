#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
int m, tot_sum;


int solve(const int cur_ind, const int sum,
          const vector<int> &coin_vals, vector<vector<int>> &mem)
{
    if (cur_ind == m)
    {
        return sum;
    }

    if (mem[cur_ind][sum] != -1)
    {
        return mem[cur_ind][sum];
    }

    // 'tot_sum / 2' is basically the knapsack's capacity here :)
    if (sum + coin_vals[cur_ind] <= tot_sum / 2)
    {
        return mem[cur_ind][sum] = max(solve(cur_ind + 1, sum + coin_vals[cur_ind], coin_vals, mem),
                                       solve(cur_ind + 1, sum, coin_vals, mem));
    }
    else
    {
        return mem[cur_ind][sum] = solve(cur_ind + 1, sum, coin_vals, mem);
    }
}


int main()
{
    cin.sync_with_stdio(0);

    int n;
    cin >> n;

    while (n--)
    {
        cin >> m;

        vector<int> coin_vals(m);
        tot_sum = 0;
        for (int &coin_val : coin_vals)
        {
            cin >> coin_val;

            tot_sum += coin_val;
        }
        
        vector<vector<int>> mem(m, vector<int>(tot_sum / 2 + 1, -1));
        cout << tot_sum - 2 * solve(0, 0, coin_vals, mem) << "\n";
    }
}
