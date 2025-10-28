#include <iostream>
#include <fstream>
#include <cstdio>
#include <string>
#include <stack>
#include <queue>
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
using LD = double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
using pld = pair<LD, LD>;
const int MAX_N = 20;
vector<LD> prob_chosen, buying_probs;
int N, r;
LD res;


// Iterate through all the possible combinations N choose r
// in the 'buying_probs' array.
LD get_total_prob(const int i, const int k, const int n)
{
    static bitset<MAX_N + 1> is_buying;
    static LD cur_prob = 1;

    if (k == 0)
    {
        for (int q = 0; q < n; ++q)
        {
            if (!is_buying[q])
            {
                cur_prob *= 1 - buying_probs[q];
            }
        }

        LD aux = cur_prob;
        for (int q = 0; q < n; ++q)
        {
            if (is_buying[q])
            {
                prob_chosen[q] += cur_prob;
            }
            else
            {
                aux /= 1 - buying_probs[q];
            }
        }

        res += cur_prob;
        cur_prob = aux;
        return 0;
    }

    for (int j = i; j < n; ++j)
    {
        is_buying[j] = true;
        cur_prob *= buying_probs[j];
        get_total_prob(j + 1, k - 1, n);
        cur_prob /= buying_probs[j];
        is_buying[j] = false;
    }

    if (k == r)
    {
        return res;
    }
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cout.precision(6);
    cout.flags(ios::fixed);

    for (int CASE_NR = 1; cin >> N >> r, N; ++CASE_NR)
    {
        prob_chosen.assign(N, 0);
        buying_probs.resize(N);
        for (LD &buying_prob : buying_probs)
        {
            cin >> buying_prob;
        }

        cout << "Case " << CASE_NR << ":\n";
        if (r == 0)
        {
            for (int i = 0; i < N; ++i)
            {
                cout << 0.0 << "\n";
            }
        }
        else
        {
            LD total_prob = get_total_prob(0, r, N);

            for (int i = 0; i < N; ++i)
            {
                cout << prob_chosen[i] / total_prob << "\n";
            }
        }

        res = 0;
    }
}
