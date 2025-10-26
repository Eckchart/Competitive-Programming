#include <iostream>
#include <bitset>
#include <string>
#include <vector>
using namespace std;


int main()
{
    cin.sync_with_stdio(0);

    string s;
    cin >> s;
    int len = s.size();

    for (int i = 0; i + 25 < len; ++i)
    {
        bitset<100> was_met;
        bool found_ans = true;
        for (int j = i; j <= i + 25; ++j)
        {
            if (was_met[s[j]])
            {
                found_ans = false;
                break;
            }
            else if (s[j] != '?')
            {
                was_met[s[j]] = true;
            }
        }

        if (found_ans)
        {
            vector<char> to_insert;
            for (char chr = 'A'; chr <= 'Z'; ++chr)
            {
                if (!was_met[chr])
                {
                    to_insert.emplace_back(chr);
                }
            }

            string new_str;
            new_str.resize(len);
            for (int q = 0; q < i; ++q)
            {
                new_str[q] = s[q] == '?' ? 'E' : s[q];
            }
            for (int q = i, vec_index = 0; q <= i + 25; ++q)
            {
                new_str[q] = s[q] == '?' ? to_insert[vec_index++] : s[q];
            }
            for (int q = i + 26; q < len; ++q)
            {
                new_str[q] = s[q] == '?' ? 'E' : s[q];
            }

            cout << new_str;
            return 0;
        }
    }

    cout << "-1";
}