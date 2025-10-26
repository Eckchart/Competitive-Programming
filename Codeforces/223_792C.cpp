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
int cnt_mod3[3];


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    string n;
    cin >> n;
    int len = n.size();

    deque<int> str(len);
    int mod_sum_digs = 0;
    for (int i = 0; i < len; ++i)
    {
        str[i] = n[i] - '0';
        mod_sum_digs = (mod_sum_digs + str[i]) % 3;
        ++cnt_mod3[str[i] % 3];
    }

    array<int, 3> to_del = {-1, -1, -1};
    string res_str1, res_str2;
    switch (mod_sum_digs)
    {
    case 0:
        cout << n;

        return 0;
        
    default:  // 0 < mod_sum_digs <= 2
        int two_occ = mod_sum_digs ^ 3, one_occ = mod_sum_digs;
    
        if (cnt_mod3[two_occ] <= 1 && cnt_mod3[one_occ] == 0 && cnt_mod3[0] == 0)
        {
            cout << "-1";
            return 0;
        }

        if (cnt_mod3[one_occ] != 0)
        {
            for (int i = len - 1; ~i; --i)
            {
                if (str[i] % 3 == one_occ)
                {
                    to_del[0] = i;

                    break;
                }
            }
        }
        for (int i = len - 1; ~i; --i)
        {
            if (str[i] % 3 == two_occ)
            {
                if (to_del[1] != -1)
                {
                    to_del[2] = i;

                    break;
                }
                to_del[1] = i;
            }
        }
    }

    for (int pos = 0; pos < len; ++pos)
    {
        int nr = str[pos];
        
        if (pos != to_del[1] && pos != to_del[2])
        {
            res_str2 += nr + '0';
        }
        if (pos != to_del[0])
        {
            res_str1 += nr + '0';
        }
    }
    if (to_del[0] == -1)
    {
        res_str1 = "";
    }
    if (to_del[2] == -1)
    {
        res_str2 = "";
    }

    int len1 = res_str1.size(), len2 = res_str2.size();
    if (res_str1.empty() && res_str2.empty())
    {
        cout << "-1";
    }
    else
    {
        int i1 = 0, i2 = 0;
        for (; i1 < len1 && res_str1[i1] == '0'; ++i1)
            ;
        for (; i2 < len2 && res_str2[i2] == '0'; ++i2)
            ;

        if (i1 == len1 && i2 == len2)
        {
            cout << "0";
        }

        string output1 = res_str1.substr(i1, res_str1.npos);
        string output2 = res_str2.substr(i2, res_str2.npos);
        cout << (len1 - i1 > len2 - i2 ? output1 : output2);
    }
}


// My attempt at an explanation for why it's enough to only check the function outputs
// of the substrings [a1..n], a[2..n] and a[3..n] (**From the Editorial**):
/*
 * - Say (ALL) the digits you needed to delete were after (but possibly including) a[2],
 *   i.e. you *don't* need to delete the *FIRST* nonzero digit in order to get the
 *   optimal result. Then, if you paid attention to what the described function does, you'll see
 *   that it will give the optimal result when you pass it the substring [a1...n].

 * - Say that of the digits you needed to delete, a[1] was (NECESSARILY) one of them.
 *   - If a[2] was also one of the digits you needed to delete, then simply taking the substring [a3..n] will give
 *     you the answer (you don't even have to pass that substring to the function).
 *   - Otherwise, the (optimal) result will be given by the function when you pass it the substring [a2..n]
 *     (so if you HAD to delete a[1] for the optimal answer, and some other nonzero digit beginning with,
 *     and including, a[3], then it's pretty obvious the optimal answer will be the one described just before
 *     this parenthesis).
 */
