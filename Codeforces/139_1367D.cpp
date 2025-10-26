#include <iostream>
#include <map>
#include <string>
#include <vector>
using namespace std;
const int INF = 0x3F3F3F3F;


int main()
{
    cin.sync_with_stdio(0);

    int q;
    cin >> q;

    while (q--)
    {
        int m;
        string s;
        cin >> s >> m;

        // 'b' array reading.
        vector<int> nrs;
        for (int i = 0; i < m; ++i)
        {
            int b;
            cin >> b;

            nrs.emplace_back(b);
        }

        // Key idea: Getting the elements in the 'b' array with current value 0, keeping their
        // indices, and afterwards subtracting from every other nonzero element the value
        // abs(i - j), where 'j' is the index of the current nonzero element, and 'i' is the
        // index of an element with value 0, 'i' running through the indices of all elements having
        // value 0.
        int precedence = m - 1, zero_cnt = 0;
        vector<vector<int>> same_precedence(50);
        while (true)
        {
            for (int i = 0; i < m; ++i)
            {
                if (nrs[i] == 0)
                {
                    ++zero_cnt;
                    nrs[i] = INF;
                    same_precedence[precedence].emplace_back(i);
                }
            }

            if (zero_cnt == m)
            {
                break;
            }
            
            for (const int &pos : same_precedence[precedence])
            {
                for (int i = 0; i < m; ++i)
                {
                    if (nrs[i] != 0)
                    {
                        nrs[i] -= abs(pos - i);
                    }
                }
            }

            --precedence;
        }

        // 'map' init.
        map<char, int> chr_cnt;
        for (const char &chr : s)
        {
            ++chr_cnt[chr];
        }

        // Also quite nontrivial: building the string itself...
        // We go from the position with the highest precedence to the one
        // with the lowest precedence (i.e. from the highest letter to the lowest one).
        char res_str[51];
        res_str[m] = '\0';
        const int &lowest_precedence = precedence, &highest_precedence = m - 1;
        auto cur_elem = chr_cnt.rbegin();
        for (int i = highest_precedence; i >= lowest_precedence; --i, ++cur_elem)
        {
            while (cur_elem->second < same_precedence[i].size())
            {
                ++cur_elem;
            }
            for (const int &pos : same_precedence[i])
            {
                res_str[pos] = cur_elem->first;
            }
        }

        cout << res_str << "\n";
    }
}