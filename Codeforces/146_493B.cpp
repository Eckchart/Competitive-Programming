#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;


int main()
{
    cin.sync_with_stdio(0);

    int n;
    cin >> n;
    
    vector<int> first, sec;
    long long sum1 = 0, sum2 = 0;
    bool last;
    while (n--)
    {
        int nr;
        cin >> nr;

        if (nr > 0)
        {
            first.emplace_back(nr);
            sum1 += nr;
            last = 0;
        }
        else
        {
            sec.emplace_back(-nr);
            sum2 += -nr;
            last = 1;
        }
    }

    if (sum1 > sum2)
    {
        cout << "first";
    }
    else if (sum2 > sum1)
    {
        cout << "second";
    }
    else
    {
        int len1 = first.size(), len2 = sec.size();

        for (int i = 0; i < min(len1, len2); ++i)
        {
            if (first[i] > sec[i])
            {
                cout << "first";
                return 0;
            }
            else if (sec[i] > first[i])
            {
                cout << "second";
                return 0;
            }
        }

        if (last == 0)
        {
            cout << "first";
        }
        else
        {
            cout << "second";
        }
    }
}