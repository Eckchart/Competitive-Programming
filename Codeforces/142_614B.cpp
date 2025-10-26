#include <iostream>
#include <iomanip>
#include <string>
using namespace std;


bool is_beautiful(const string &str_nr)
{
    bool nr_ones = 0;
    
    for (int i = 0; i < str_nr.size(); ++i)
    {
        if (str_nr[i] > '1')
        {
            return false;
        }
        if (str_nr[i] == '1')
        {
            if (nr_ones)
            {
                return false;
            }
            nr_ones = 1;
        }
    }

    return true;
}


int main()
{
    cin.sync_with_stdio(0);

    int n;
    cin >> n;
    long long ten_pows = 0;
    string non_beautiful_nr = "1";
    bool zero_present = false;

    while (n--)
    {
        string str_cur_nr;
        cin >> str_cur_nr;

        if (str_cur_nr == "0")
        {
            zero_present = true;
            continue;
        }
        if (is_beautiful(str_cur_nr))
        {
            ten_pows += str_cur_nr.size() - 1;
        }
        else
        {
            non_beautiful_nr = str_cur_nr;
        }
    }

    if (zero_present)
    {
        cout << "0";
        return 0;
    }

    cout << non_beautiful_nr << setfill('0') << setw(ten_pows) << "";
}