#include <iostream>
#include <cstring>
#include <string>
using namespace std;
const int MAX_LEN = 1e5;


int main()
{
    cin.sync_with_stdio(0);

    char s[MAX_LEN + 1];
    cin >> s;
    int len_s = strlen(s);

    int cur_index = 0;
    for (; cur_index < len_s && s[cur_index] == '0'; ++cur_index)
    {
        cout << "0";
    }

    int cur_chr_cnt = 0;
    for (; cur_index < len_s && s[cur_index] != '2'; ++cur_index)
    {
        if (s[cur_index] == '1')
        {
            ++cur_chr_cnt;
        }
        else
        {
            cout << "0";
        }
    }
    for (; cur_chr_cnt--; cout << "1")
        ;

    string rem_output;
    for (; cur_index < len_s; ++cur_index)
    {
        if (s[cur_index] == '1')
        {
            cout << "1";
        }
        else
        {
            rem_output += s[cur_index];
        }
    }

    cout << rem_output;
}
