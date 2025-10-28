#include <iostream>
using namespace std;


struct Tripalosky
{
    int day = 0, month = 0, year = 0, consum = 0;
};


bool is_consec_date(Tripalosky last_entry, const Tripalosky &entry)
{
    bool is_leap_year;
    if (last_entry.year % 4 == 0)
    {
        if (last_entry.year % 100 == 0)
        {
            if (last_entry.year % 400 == 0)
            {
                is_leap_year = true;
            }
            else
            {
                is_leap_year = false;
            }
        }
        else
        {
            is_leap_year = true;
        }
    }
    else
    {
        is_leap_year = false;
    }
    
    if (last_entry.month == 1 || last_entry.month == 3 || last_entry.month == 5 || last_entry.month == 7 ||
        last_entry.month == 8 || last_entry.month == 10 || last_entry.month == 12)
    {
        if (last_entry.day == 31)
        {
            last_entry.day = 1;
            if (last_entry.month == 12)
            {
                last_entry.month = 1;
                ++last_entry.year;
            }
            else
            {
                ++last_entry.month;
            }
        }
        else
        {
            ++last_entry.day;
        }
    }
    else if (last_entry.month != 2)
    {
        if (last_entry.day == 30)
        {
            last_entry.day = 1;
            ++last_entry.month;
        }
        else
        {
            ++last_entry.day;
        }
    }
    else
    {
        if (last_entry.day == 29)
        {
            last_entry.day = 1;
            last_entry.month = 3;
        }
        else if (last_entry.day == 28)
        {
            if (is_leap_year)
            {
                ++last_entry.day;
            }
            else
            {
                last_entry.day = 1;
                last_entry.month = 3;
            }
        }
        else
        {
            ++last_entry.day;
        }
    }
    
    return last_entry.day == entry.day && last_entry.month == entry.month && last_entry.year == entry.year;
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n;
    while (true)
    {
        int nr_days = 0, sum = 0;
        Tripalosky last_entry;

        cin >> n;
        if (n == 0)
        {
            break;
        }
        
        while (n--)
        {
            Tripalosky entry;
            cin >> entry.day >> entry.month >> entry.year >> entry.consum;

            if (is_consec_date(last_entry, entry))
            {
                ++nr_days;
                sum += entry.consum - last_entry.consum;
            }

            last_entry = entry;
        }

        cout << nr_days << " " << sum << "\n";
    }
}
