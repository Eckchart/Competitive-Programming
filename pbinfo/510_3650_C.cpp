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
const int MAX_N = 2e5;


int main()
{
    ifstream cin("perechi.in");
    ofstream cout("perechi.out");

    const string hex_alph = "0123456789ABCDEF";
    unordered_map<char, int> dig_alph_idx;
    dig_alph_idx.reserve(4 * 16);
    dig_alph_idx.max_load_factor(0.25);
    for (int i = 0; i < 16; ++i)
    {
        dig_alph_idx[hex_alph[i]] = i;
    }

    unordered_set<string> hex_nrs;
    hex_nrs.reserve(4 * MAX_N);
    hex_nrs.max_load_factor(0.25);
    unordered_map<string, ll> str_occ;
    str_occ.reserve(4 * MAX_N);
    str_occ.max_load_factor(0.25);
    string hex_nr;
    while (cin >> hex_nr)
    {
        sort(begin(hex_nr), end(hex_nr));
        hex_nr.erase(unique(begin(hex_nr), end(hex_nr)), end(hex_nr));
        ++str_occ[hex_nr];
        hex_nrs.emplace(hex_nr);
    }

    auto get_opposite = [&](const string &hex_nr) -> string
    {
        int occ[16]{};
        for (const char dig : hex_nr)
        {
            ++occ[dig_alph_idx[dig]];
        }

        string opposite_str;
        for (const char dig : hex_alph)
        {
            if (occ[dig_alph_idx[dig]] == 0)
            {
                opposite_str += dig;
            }
        }

        return opposite_str;
    };

    ll res{};
    for (const string &hex_nr : hex_nrs)
    {
        res += str_occ[hex_nr] * str_occ[get_opposite(hex_nr)];
    }

    cout << res / 2;
}


// NOTE: Copied from 'InfoPRO' folder.
