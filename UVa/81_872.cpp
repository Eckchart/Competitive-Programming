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
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
using pld = pair<LD, LD>;
const int MAX_NR_VARS = 2e1, MAX_NR_CONSTRS = 5e1, MAX_NR_ORDERINGS = 3e2;


string Kahn(int in_degree[], const vector<char> &vars, const int cur_nr_vars, const vector<vector<char>> &adj)
{
    queue<int> in0_vars;
    // enqueue 
    for (const char &var : vars)
    {
        if (in_degree[(int)var] == 0)
        {
            in0_vars.emplace(var);
        }
    }

    int nr_vis_vars = 0;
    string res_beg_top_sort;
    while (!in0_vars.empty())
    {
        // dequeue
        const char cur_var = (char)in0_vars.front();
        in0_vars.pop();
        res_beg_top_sort += cur_var;
        ++nr_vis_vars;

        for (const char &adj_var : adj[(int)cur_var])
        {
            if (--in_degree[(int)adj_var] == 0)
            {
                in0_vars.emplace((int)adj_var);
            }
        }
    }

    return nr_vis_vars == cur_nr_vars ? res_beg_top_sort : "NO";
}


bool is_valid_ordering(const string &cur_ordering, const vector<pair<char, char>> &constrs)
{
    for (const auto &constr : constrs)
    {
        if (cur_ordering.find(constr.first) > cur_ordering.find(constr.second))
        {
            return false;
        }
    }
    return true;
}


// Backtracking :O
void get_all_valid_orderings(string &cur_ordering, const int cur_nr_vars, unordered_map<string, bool> &was_added,
                             const vector<pair<char, char>> &constrs, vector<string> &all_orderings)
{
    if (was_added[cur_ordering] || !is_valid_ordering(cur_ordering, constrs))
    {
        return;
    }
    all_orderings.emplace_back(cur_ordering);
    was_added[cur_ordering] = true;
    
    for (int i = 0; i < cur_nr_vars - 1; ++i)
    {
        for (int j = i + 1; j < cur_nr_vars; ++j)
        {
            swap(cur_ordering[i], cur_ordering[j]);

            get_all_valid_orderings(cur_ordering, cur_nr_vars, was_added, constrs, all_orderings);

            swap(cur_ordering[i], cur_ordering[j]);
        }
    }
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int t;
    cin >> t;
    cin.ignore();

    while (t--)
    {
        string cur_line;
        getline(cin, cur_line);  // skip blank line
        getline(cin, cur_line);
        istringstream cur_line_str(cur_line);
        char cur_var;
        vector<char> vars;
        vars.reserve(MAX_NR_VARS);
        int cur_nr_vars = 0;
        while (cur_line_str >> cur_var)
        {
            vars.emplace_back(cur_var);
            ++cur_nr_vars;
        }

        getline(cin, cur_line);
        cur_line_str.clear(), cur_line_str.str(cur_line);
        string constr;
        int in_degree['Z' + 1]{};  // the initializer_list actually initialises the array with 0 (:O).
        vector<pair<char, char>> constrs;
        constrs.reserve(MAX_NR_CONSTRS);
        vector<vector<char>> adj('Z' + 1);
        adj.reserve(MAX_NR_CONSTRS);
        while (cur_line_str >> constr)
        {
            constrs.push_back({constr.front(), constr.back()});
            adj[constr.front()].emplace_back(constr.back());
            ++in_degree[(int)constr.back()];
        }

        string beg_ordering = Kahn(in_degree, vars, cur_nr_vars, adj);
        if (beg_ordering == "NO")
        {
            cout << "NO\n";
            if (t)
            {
                cout << "\n";
            }
            continue;
        }

        vector<string> all_orderings;
        all_orderings.reserve(MAX_NR_ORDERINGS);
        unordered_map<string, bool> was_added;
        was_added.reserve(4 * MAX_NR_ORDERINGS);
        was_added.max_load_factor(0.25);

        get_all_valid_orderings(beg_ordering, cur_nr_vars, was_added, constrs, all_orderings);

        if (all_orderings.empty())  // Only happens when there is exactly 1 valid ordering.
        {
            all_orderings.emplace_back(beg_ordering);
        }
        sort(begin(all_orderings), end(all_orderings));
        for (const string &ordering : all_orderings)
        {
            for (int i = 0; i < cur_nr_vars - 1; ++i)
            {
                cout << ordering[i] << " ";
            }
            cout << ordering.back() << "\n";
        }
        if (t)
        {
            cout << "\n";
        }
    }
}
