#include <iostream>
#include <string>
using namespace std;


int str_digit_sum(const string &nr)
{
    int res = 0;

    for (const char digit : nr)
    {
        res += digit - '0';
    }

    return res;
}


int nr_digit_sum(int &nr)
{
    int res = 0;

    while (nr)
    {
        res += nr % 10;
        nr /= 10;
    }

    return res;
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    string n;
    cin >> n;
    if (n.size() == 1)
    {
        cout << 0;
        return 0;
    }
    
    int nr = str_digit_sum(n);
    short cnt = 1;

    while (nr / 10)
    {
        nr = nr_digit_sum(nr);
        ++cnt;
    }

    cout << cnt;
}