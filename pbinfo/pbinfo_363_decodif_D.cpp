#include <iostream>
#include <cstring>
#include <string>
using namespace std;
using UL = unsigned long;
string str, res_str;
UL len_str;


string multiplied(const string &str, const UL &n)
{
    string res_str = "";
    for (UL i = 0; i < n; ++i)
    {
        res_str += str;
    }
    return res_str;
}


string get_square_paren(UL &i, const UL &nr)
{
    string cur_str;
    static string cur_nr;
    cur_nr = "";

    for (++i; i < len_str; ++i)
    {
        if (isdigit(str[i]))
        {
            cur_nr += str[i];
        }
        else if (isalpha(str[i]))
        {
            cur_str += str[i];
        }
        else if (str[i] == '[')
        {
            cur_str += get_square_paren(i, stoul(cur_nr));
        }
        else  // str[i] = ']'
        {
            return multiplied(cur_str, nr);
        }
    }
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    cin >> str;
    len_str = str.size();
    string cur_nr;

    for (UL i = 0; i < len_str; ++i)
    {
        if (isdigit(str[i]))
        {
            cur_nr += str[i];
        }
        else if (isalpha(str[i]))
        {
            res_str += str[i];
        }
        else  // str[i] = '['
        {
            res_str += get_square_paren(i, stoul(cur_nr));
            cur_nr = "";
        }
    }

    cout << res_str;
}


// ID: #2088.