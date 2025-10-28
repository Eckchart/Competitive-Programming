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
const string given_magic_string = "fox";
const int len_magic_string = given_magic_string.size();


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int N;
    string s;
    cin >> N >> s;

    vector<char> chrs;
    int cur_stack_size = 0;
    for (const char chr : s)
    {
        chrs.emplace_back(chr);
        if (++cur_stack_size >= len_magic_string)
        {
            bool found_magic_string = true;
            for (int i = len_magic_string; i; --i)
            {
                found_magic_string &= chrs[cur_stack_size - i] == given_magic_string[len_magic_string - i];
            }

            if (found_magic_string)
            {
                for (int i = 0; i < len_magic_string; ++i)
                {
                    chrs.pop_back();
                }
                cur_stack_size -= len_magic_string;
                N -= len_magic_string;
            }
        }
    }

    cout << N;
}


// More general solution.
