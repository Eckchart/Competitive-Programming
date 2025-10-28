#include <iostream>
#include <fstream>
#include <cstdio>
#include <string>
#include <stack>
#include <queue>
#include <random>
#include <deque>
#include <cassert>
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
#include <forward_list>
#include <array>
#include <cstring>
#include <cmath>
#include <tuple>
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
    ios::sync_with_stdio(0);
    cin.tie(0);

    int N, M;
    cin >> N >> M;

    int tot_votes = 0;
    vector<int> votes(N);
    for (int &vote : votes)
    {
        cin >> vote;

        tot_votes += vote;
    }
    int nr_can_select = 0;
    for (const int vote : votes)
    {
        if (vote * 4 * M >= tot_votes && ++nr_can_select == M)
        {
            puts("Yes");
            return 0;
        }
    }

    puts("No");
}
