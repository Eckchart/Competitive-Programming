#include <iostream>
#include <vector>
#include <algorithm>
#include <tuple>
#include <bitset>
using namespace std;
using pii = pair<int, int>;
using tiii = tuple<int, int, int>;


inline bool comp(const tiii &req1, const tiii &req2)
{
    return get<1>(req1) > get<1>(req2);
}


int main()
{
    cin.sync_with_stdio(0);

    int n;
    cin >> n;

    vector<tiii> reqs;
    for (int i = 0; i < n; ++i)
    {
        int group_size, total_payment;
        cin >> group_size >> total_payment;

        reqs.push_back(make_tuple(group_size, total_payment, i + 1));
    }

    int k;
    cin >> k;

    vector<pii> tables_size;
    for (int i = 0; i < k; ++i)
    {
        int table_size;
        cin >> table_size;

        tables_size.push_back({table_size, i + 1});
    }

    sort(begin(reqs), end(reqs), comp);
    sort(begin(tables_size), end(tables_size));

    int nr_acc_reqs = 0, total_sum = 0;
    vector<pii> acc_reqs;
    bitset<1000> was_acc;
    for (int j = 0; j < k; ++j)
    {
        for (int i = 0; i < n; ++i)
        {
            if (!was_acc[i] && get<0>(reqs[i]) <= tables_size[j].first)
            {
                was_acc[i] = true;
                ++nr_acc_reqs;
                total_sum += get<1>(reqs[i]);
                acc_reqs.push_back({get<2>(reqs[i]), tables_size[j].second});
                break;
            }
        }
    }

    cout << nr_acc_reqs << " " << total_sum << "\n";
    for (const pii &acc_req : acc_reqs)
    {
        cout << acc_req.first << " " << acc_req.second << "\n";
    }
}
