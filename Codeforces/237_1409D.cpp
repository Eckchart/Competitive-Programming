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


int get_dig_sum(const deque<char> &n)
{
    int dig_sum = 0;
    for (const char &chr : n)
    {
        dig_sum += chr - '0';
    }

    return dig_sum;
}


int get_dig_sum(ULL nr)
{
    int dig_sum = 0;
    while (nr)
    {
        dig_sum += nr % 10;
        nr /= 10;
    }

    return dig_sum;
}


ULL get_next(ULL nr, deque<int> &res, int &beg_digit)
{
    ULL aux_nr = nr;
    string rev_to_add_now;

    int aux_beg_digit = beg_digit;
    while (aux_beg_digit--)
    {
        rev_to_add_now += "0";
        nr /= 10;
    }
    
    while (nr % 10 == 0)
    {
        rev_to_add_now += "0";
        res.emplace_front(0);
        ++beg_digit;
        nr /= 10;
    }
    res.emplace_front(10 - nr % 10);
    ++beg_digit;

    rev_to_add_now += to_string(10 - nr % 10);
    reverse(begin(rev_to_add_now), end(rev_to_add_now));
    ULL to_add_now = stoull(rev_to_add_now);

    return aux_nr + to_add_now;
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int t;
    cin >> t;

    while (t--)
    {
        string input_nr;
        int s;
        cin >> input_nr >> s;
        deque<char> n;
        for (const char &chr : input_nr)
        {
            n.emplace_back(chr);
        }

        int dig_sum = get_dig_sum(n);
        if (dig_sum <= s)
        {
            cout << "0\n";
        }
        else
        {
            int beg_digit = 0;
            deque<int> res;
            ULL cur_nr = stoull(input_nr);
            while (get_dig_sum(cur_nr) > s)
            {
                cur_nr = get_next(cur_nr, res, beg_digit);
            }

            for (const int &digit : res)
            {
                cout << digit;
            }
            cout << "\n";
        }
    }
}
