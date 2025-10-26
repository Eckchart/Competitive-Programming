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


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int n;
    cin >> n;

    vector<tuple<string, int, int>> guesses;
    for (int i = 0; i < n; ++i)
    {
        string nr;
        int bulls, cows;
        cin >> nr >> bulls >> cows;

        guesses.push_back(make_tuple(nr, bulls, cows));
    }

    vector<string> valid_nrs;
    for (char a = '0'; a <= '9'; ++a)
    {
        for (char b = '0'; b <= '9'; ++b)
        {
            for (char c = '0'; c <= '9'; ++c)
            {
                for (char d = '0'; d <= '9'; ++d)
                {
                    if (a == b || a == c || a == d || b == c || b == d || c == d)
                    {
                        continue;
                    }
                    
                    string cur_nr(4, '?');
                    cur_nr[0] = a, cur_nr[1] = b, cur_nr[2] = c, cur_nr[3] = d;

                    int cur_nr_bulls = 0, cur_nr_cows = 0;
                    bool all_valid = true;
                    for (const auto &guess : guesses)
                    {
                        const string &guess_nr = get<0>(guess);
                        
                        for (int i = 0; i < 4; ++i)
                        {
                            if (guess_nr[i] == cur_nr[i])
                            {
                                ++cur_nr_bulls;
                            }
                            else if (guess_nr[i] == a || guess_nr[i] == b || guess_nr[i] == c || guess_nr[i] == d)
                            {
                                ++cur_nr_cows;
                            }
                        }

                        if (cur_nr_bulls != get<1>(guess) || cur_nr_cows != get<2>(guess))
                        {
                            all_valid = false;
                            break;
                        }

                        cur_nr_bulls = cur_nr_cows = 0;
                    }

                    if (all_valid)
                    {
                        valid_nrs.emplace_back(cur_nr);
                        if (valid_nrs.size() == 2)
                        {
                            goto quack;
                        }
                    }
                }
            }
        }
    }

quack:
    if (valid_nrs.empty())
    {
        cout << "Incorrect data";
    }
    else if (valid_nrs.size() == 1)
    {
        cout << valid_nrs.front();
    }
    else
    {
        cout << "Need more data";
    }
}
