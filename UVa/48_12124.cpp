#include <iostream>
#include <unordered_set>
#include <algorithm>
#include <string>
#include <vector>
#include <sstream>
#include <unordered_map>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
const int &MAX_QUALITY = 1e9, &MAX_PRICE = 1e6;


struct Component
{
    string type, name;
    int price, quality;
};


bool can_have(const int quality, int budget,
              unordered_map<string, vector<pii>> &to_choose, const unordered_set<string> &to_iterate)
{
    for (const string &comp_type : to_iterate)
    {
        int min_price = MAX_PRICE + 1;
        for (const pii &elem : to_choose[comp_type])
        {
            if (elem.first >= quality)
            {
                min_price = min(min_price, elem.second);
            }
        }

        if (min_price == MAX_PRICE + 1)
        {
            return false;
        }
        else
        {
            budget -= min_price;
        }

        if (budget < 0)
        {
            return false;
        }
    }

    return true;
}             


int b_search(const int budget, unordered_map<string, vector<pii>> &to_choose,
             const unordered_set<string> &to_iterate)
{
    int left = 0, right = MAX_QUALITY, cur_qual;
    int res_qual;
    while (left <= right)
    {
        cur_qual = left + (right - left) / 2;

        if (can_have(cur_qual, budget, to_choose, to_iterate))
        {
            res_qual = cur_qual;
            left = cur_qual + 1;
        }
        else
        {
            right = cur_qual - 1;
        }
    }

    return res_qual;
}


int main()
{
    cin.sync_with_stdio(0);

    int t;
    cin >> t;

    while (t--)
    {
        int n, b;
        cin >> n >> b;
        cin.ignore();

        unordered_set<string> to_iterate;
        unordered_map<string, vector<pii>> to_choose;
        to_choose.reserve(4 * 1e3);
        to_choose.max_load_factor(0.25);
        to_iterate.reserve(4 * 1e3);
        to_iterate.max_load_factor(0.25);
        string min_comp;
        for (int k = 0; k < n; ++k)
        {
            string cur_comp;
            getline(cin, cur_comp);
            istringstream comp_stream(cur_comp);

            Component parsed_comp;
            for (int i = 0; i < 4; ++i)
            {
                static string cur_str;
                comp_stream >> cur_str;
                
                switch (i)
                {
                case 0:
                    parsed_comp.type = cur_str;
                    break;
                
                case 1:
                    parsed_comp.name = cur_str;
                    break;

                case 2:
                    parsed_comp.price = stoi(cur_str);
                    break;

                default:
                    parsed_comp.quality = stoi(cur_str);
                }
            }

            to_iterate.emplace(parsed_comp.type);
            to_choose[parsed_comp.type].push_back({parsed_comp.quality, parsed_comp.price});
        }

        for (const string &comp_type : to_iterate)
        {
            sort(begin(to_choose[comp_type]), end(to_choose[comp_type]));
        }

        cout << b_search(b, to_choose, to_iterate) << "\n";
    }
}
