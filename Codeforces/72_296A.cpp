#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>
using namespace std;
unordered_map<short, short> occ;


inline bool comp(const pair<short, short> &elem1, const pair<short, short> &elem2)
{
    return elem1.second < elem2.second;
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    short n;
    cin >> n;
    vector<short> nrs;

    for (short i = 0; i < n; ++i)
    {
        short nr;
        cin >> nr;

        nrs.emplace_back(nr);
        ++occ[nr];
    }

    const auto &nr_max_duplicates = *max_element(occ.begin(), occ.end(), comp);

    // i.e., 'if max_nr_duplicates.second <= ceil(n / 2.0)'.
    if (nr_max_duplicates.second <= (n + 1) / 2)
    {
        cout << "YES";
    }
    else
    {
        cout << "NO";
    }
}