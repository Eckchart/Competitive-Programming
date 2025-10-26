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
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using pdd = pair<double, double>;
using pld = pair<ld, ld>;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int t;
    cin >> t;

    while (t--)
    {
        int n, q;
        string s;
        cin >> n >> q >> s;
        const int len_s = s.size();
        
        while (q--)
        {
            int left, right;
            cin >> left >> right;
            --left, --right;

            bool found_sol = false;
            for (int cur_cutpoint = left; cur_cutpoint < right && !found_sol; ++cur_cutpoint)
            {
                int i, left_cut_ptr = left;
                for (i = 0; i < len_s && left_cut_ptr <= cur_cutpoint; ++i)
                {
                    if (s[i] == s[left_cut_ptr])
                    {
                        ++left_cut_ptr;
                    }
                }
                int &right_cut_ptr = left_cut_ptr;
                for (++i; i < len_s && right_cut_ptr <= right; ++i)
                {
                    if (s[i] == s[right_cut_ptr])
                    {
                        ++right_cut_ptr;
                    }
                }

                if (right_cut_ptr == right + 1)
                {
                    found_sol = true;
                }
            }
            
            cout << (found_sol ? "yEs" : "nO") << "\n";
        }
    }
}
