#include <bits/stdc++.h>
#include <cassert>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pl = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;


inline bool is_prime_dig(const char dig)
{
    return dig == '2' || dig == '3' || dig == '5' || dig == '7';
}


int main()
{
    ifstream cin("becuri1.in");
    ofstream cout("becuri1.out");

    int C, N;
    cin >> C >> N;

    // .first = the string itself;
    // .second = the length of the string.
    vector<pair<string, int>> nrs(N);
    int max_nr_digs{}, res1{};
    for (auto &nr : nrs)
    {
        cin >> nr.first;
        nr.second = nr.first.size();

        max_nr_digs = max(max_nr_digs, nr.second);
        res1 += is_prime_dig(nr.first.front());
    }

    switch (C)
    {
    case 1:
        cout << res1;
        
        break;

    case 2:
    {
        int res2{};
        for (int i = 0; i < max_nr_digs; ++i)
        {
            int cur_res2{};
            for (const auto &nr : nrs)
            {
                cur_res2 += is_prime_dig(nr.first[i % nr.second]);
            }
            res2 = max(res2, cur_res2);
        }

        cout << res2;

        break;
    }

    default:  // C = 3
    {
        // .first = max. nr. of occurrences;
        // .second = indexes of the lightbulbs with the max. nr. of occurrences.
        pair<int, vector<int>> res3;

        for (int i = 0; i < N; ++i)
        {
            int cur_res3{};
            for (int j = 0; j < max_nr_digs; ++j)
            {
                cur_res3 += is_prime_dig(nrs[i].first[j % nrs[i].second]);
            }
            if (cur_res3 > res3.first)
            {
                res3.first = cur_res3;
                res3.second.clear();
                res3.second.emplace_back(i + 1);
            }
            else if (cur_res3 == res3.first)
            {
                res3.second.emplace_back(i + 1);
            }
        }

        if (res3.first == 0)
        {
            cout << "-1";
        }
        else
        {
            for (const int res_idx : res3.second)
            {
                cout << res_idx << " ";
            }
        }
    }
    }
}
