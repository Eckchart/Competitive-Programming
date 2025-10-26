#include <iostream>
#include <string>
using namespace std;


// Maximum length of 'a' is small enough that we can do this (it's its
// number of digits, so this has complexity O(log2(a))).
void shift_right(string &a, const int &beg, const int &max_digit_pos)
{
    char last = a[beg];

    for (int i = beg + 1; i <= max_digit_pos; ++i)
    {
        char aux = a[i];
        a[i] = last;
        last = aux;
    }
}


int main()
{
    cin.sync_with_stdio(0);

    string a;
    int k;
    cin >> a >> k;
    int str_len = a.size();

    while (k)
    {
        static int cur_digit_pos = 0;

        char max_digit = '0';
        int max_digit_pos;
        for (int i = cur_digit_pos + 1; i < str_len && i <= cur_digit_pos + k; ++i)
        {
            if (a[i] > max_digit)
            {
                max_digit = a[i];
                max_digit_pos = i;
            }
        }

        if (max_digit > a[cur_digit_pos])
        {
            shift_right(a, cur_digit_pos, max_digit_pos);
            a[cur_digit_pos] = max_digit;
            k -= max_digit_pos - cur_digit_pos;
        }

        if (++cur_digit_pos == str_len)
        {
            break;
        }
    }

    cout << a;
}
