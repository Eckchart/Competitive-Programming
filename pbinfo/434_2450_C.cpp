#include <fstream>
#include <iostream>
#include <cstdio>
#include <string>
#include <stack>
#include <queue>
#include <deque>
#include <cassert>
#include <random>
#include <set>
#include <map>
#include <unordered_set>
#include <unordered_map>
#include <numeric>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <vector>
#include <list>
#include <tuple>
#include <forward_list>
#include <array>
#include <cstring>
#include <cmath>
#include <complex>
#include <bitset>
#include <climits>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
using pld = pair<LD, LD>;


int main()
{
    ifstream cin("ramen.in");
    ofstream cout("ramen.out");

    int N, D;
    cin >> N >> D;

    vector<array<int, 3>> commands(N);
    set<int> optimal_times;
    for (int i = 0; i < N; ++i)
    {
        cin >> commands[i][0] >> commands[i][1];
        commands[i][2] = i;
        optimal_times.emplace(commands[i][0]);
    }
    sort(begin(commands), end(commands), [](const array<int, 3> &command1, const array<int, 3> &command2)
    {
        if (command1[1] == command2[1])
        {
            return command1[0] < command2[0];
        }
        return command1[1] < command2[1];
    });

    vector<int> res_times(N);
    for (const auto &cur_command : commands)
    {
        const auto optimal_pos = optimal_times.lower_bound(cur_command[0] - cur_command[1] - D);
        res_times[cur_command[2]] = *optimal_pos + D + cur_command[1];
        optimal_times.erase(optimal_pos);
    }

    for (const int res_time : res_times)
    {
        cout << res_time << "\n";
    }
}
