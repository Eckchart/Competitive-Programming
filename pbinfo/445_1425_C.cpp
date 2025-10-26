#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pl = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;
const int MAX_N = 9e5, MAX_NR = 2e6;


int main()
{
    ifstream cin("ghirlande.in");
    ofstream cout("ghirlande.out");

    int T, N;
    cin >> T >> N;

    bitset<MAX_NR + 1> occ;
    vector<pi> cols(N), idxs(MAX_NR + 1, {-1, -1});
    for (int i = 0; i < N; ++i)
    {
        cin >> cols[i].first >> cols[i].second;

        occ[cols[i].first].flip();
        occ[cols[i].second].flip();
        if (idxs[cols[i].first].first == -1)
        {
            idxs[cols[i].first].first = i;
        }
        else
        {
            idxs[cols[i].first].second = i;
        }
        if (idxs[cols[i].second].first == -1)
        {
            idxs[cols[i].second].first = i;
        }
        else
        {
            idxs[cols[i].second].second = i;
        }
    }

    int res = 0;
    pi ends;
    for (pi &col : cols)
    {
        if (occ[col.first])
        {
            if (ends.first == 0)
            {
                ends.first = col.first;
            }
            else
            {
                ends.second = col.first;
            }
            res += col.first;
        }
        else if (occ[col.second])
        {
            if (ends.first == 0)
            {
                ends.first = col.second;
            }
            else
            {
                ends.second = col.second;
            }
            res += col.second;
        }
    }

    switch (T)
    {
    case 1:
    {
        cout << res;

        break;
    }

    default:  // T = 2
    {
        ends = {min(ends.first, ends.second), max(ends.first, ends.second)};
        int cur_out_idx, last_idx;
        pi cur_garland = cols[last_idx = cur_out_idx = idxs[ends.first].first];
        while (true)
        {
            cout << cur_out_idx + 1 << " ";

            if (cur_garland == cols[idxs[ends.second].first])
            {
                break;
            }

            if (idxs[cur_garland.first].second == -1)
            {
                if (idxs[cur_garland.second].first != last_idx)
                {
                    last_idx = cur_out_idx;
                    cur_garland = cols[cur_out_idx = idxs[cur_garland.second].first];
                }
                else
                {
                    last_idx = cur_out_idx;
                    cur_garland = cols[cur_out_idx = idxs[cur_garland.second].second];
                }
            }
            else if (idxs[cur_garland.second].second == -1)
            {
                if (idxs[cur_garland.first].first != last_idx)
                {
                    last_idx = cur_out_idx;
                    cur_garland = cols[cur_out_idx = idxs[cur_garland.first].first];
                }
                else
                {
                    last_idx = cur_out_idx;
                    cur_garland = cols[cur_out_idx = idxs[cur_garland.first].second];
                }
            }
            else
            {
                const int to_check_idxs[] = {idxs[cur_garland.first].first, idxs[cur_garland.first].second, idxs[cur_garland.second].first, idxs[cur_garland.second].second};
                for (const int cur_to_check_idx : to_check_idxs)
                {
                    if (cur_to_check_idx != last_idx && cur_to_check_idx != cur_out_idx)
                    {
                        // It is guaranteed (or should be) that the other 3 indices *WERE* visited
                        // (or we are currently at one of them), i.e. vis_idx[p] = TRUE, for any 'p'
                        // in 'to_check_idxs', besides this one (this 'cur_to_check_idx' we are currently at).
                        // Or, I suppose, equivalently, vis_idx[p] = FALSE, for any 'p' in 'to_check_idxs', *EXACTLY* *once*.
                        last_idx = cur_out_idx;
                        cur_garland = cols[cur_out_idx = cur_to_check_idx];
                        break;
                    }
                }
            }
        }
    }
    }
}
