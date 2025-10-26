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


inline bool comp(const pair<string, int> name1, const pair<string, int> name2)
{
    if (name1.second != name2.second)
    {
        return name1.second > name2.second;
    }
    return name1.first < name2.first;
}


inline void update(unordered_map<string, int> &PF, const pair<string, string> cur_names,
                   const int nr_points, const string my_name)
{
    if (cur_names.second == my_name)
    {
        PF[cur_names.first] += nr_points;
    }
    else if (cur_names.first == my_name)
    {
        PF[cur_names.second] += nr_points;
    }
    else
    {
        PF.insert({cur_names.first, 0});
        PF.insert({cur_names.second, 0});
    }
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    string my_name;
    cin >> my_name;
    int n;
    cin >> n;
    cin.ignore();

    unordered_map<string, int> PF;
    PF.reserve(4 * 2 * n);
    PF.max_load_factor(0.25);
    while (n--)
    {
        string line;
        getline(cin, line);
        istringstream line_str(line);
        string str;
        line_str >> str;
        pair<string, string> cur_names = {str, ""};

        int nr_points;
        line_str >> str;
        if (str == "posted")
        {
            nr_points = 15;

            line_str >> str >> str;
            cur_names.second = str.substr(0, str.find("'"));
            update(PF, cur_names, nr_points, my_name);
        }
        else if (str == "commented")
        {
            nr_points = 10;

            line_str >> str >> str;
            cur_names.second = str.substr(0, str.find("'"));
            update(PF, cur_names, nr_points, my_name);
        }
        else
        {
            nr_points = 5;

            line_str >> str;
            cur_names.second = str.substr(0, str.find("'"));
            update(PF, cur_names, nr_points, my_name);
        }
    }

    vector<pair<string, int>> to_sort_names;
    for (const auto &name : PF)
    {
        to_sort_names.push_back(name);
    }
    sort(begin(to_sort_names), end(to_sort_names), comp);

    for (const auto &name : to_sort_names)
    {
        cout << name.first << "\n";
    }
}
