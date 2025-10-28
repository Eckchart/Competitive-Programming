#include "bits/stdc++.h"
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pl = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;
const int MAX_NR = 1e3;


class WeirdSort
{
public:
    vector<int> sortArray(vector<int> data)
    {
        int cur_occ[MAX_NR + 1]{};
        set<int> unique_nrs;
        for (const int nr : data)
        {
            unique_nrs.emplace(nr);
            ++cur_occ[nr];
        }

        vector<int> res;
        for (const int unique_nr : unique_nrs)
        {
            if (!cur_occ[unique_nr + 1])
            {
                while (cur_occ[unique_nr]--)
                {
                    res.emplace_back(unique_nr);
                }
            }
            else
            {
                const auto optimal_nr_pos = unique_nrs.upper_bound(unique_nr + 1);
                if (optimal_nr_pos != end(unique_nrs))
                {
                    while (cur_occ[unique_nr]--)
                    {
                        res.emplace_back(unique_nr);
                    }
                    res.emplace_back(*optimal_nr_pos);
                    if (--cur_occ[*optimal_nr_pos] == 0)
                    {
                        unique_nrs.erase(optimal_nr_pos);
                    }
                }
                else
                {
                    while (cur_occ[unique_nr + 1]--)
                    {
                        res.emplace_back(unique_nr + 1);
                    }
                    unique_nrs.erase(unique_nrs.find(unique_nr + 1));
                    while (cur_occ[unique_nr]--)
                    {
                        res.emplace_back(unique_nr);
                    }
                }
            }
        }

        return res;
    }
};
