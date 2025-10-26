#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;


int main()
{
    cin.sync_with_stdio(0);

    int n;
    cin >> n;
    vector<int> nrs;

    for (int i = 0; i < n; ++i)
    {
        int nr;
        cin >> nr;

        nrs.emplace_back(nr);
    }

    // (Regarding '1 1') Or any two equal numbers <= n (and >= 1), obviously.
    if (is_sorted(begin(nrs), end(nrs)))
    {
        cout << "yes\n1 1";
        return 0;
    }
    
    int beg_decr = -1, end_decr = -1;
    for (int i = 0; i < n - 1; ++i)
    {
        if (nrs[i] > nrs[i + 1] && beg_decr == -1)
        {
            beg_decr = i;
        }
        else if (nrs[i] < nrs[i + 1] && beg_decr != -1 && end_decr == -1)
        {
            end_decr = i;
        }
    }

    // If decreasing subsequence ends at the end of the array.
    if (beg_decr != -1 && end_decr == -1)
    {
        end_decr = n - 1;
    }

    if (beg_decr == -1 && end_decr == -1)
    {
        cout << "no";
        return 0;
    }

    reverse(begin(nrs) + beg_decr, begin(nrs) + end_decr + 1);

    if (is_sorted(begin(nrs), end(nrs)))
    {
        cout << "yes\n";
        cout << beg_decr + 1 << " " << end_decr + 1;
    }
    else
    {
        cout << "no";
    }
}