#include <iostream>
#include <unordered_set>
#include <algorithm>
#include <climits>
using namespace std;
int n, min_nr = INT_MAX;
unordered_set<int> a, b;


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    cin >> n;

    for (int i = 0, nr; i < n; ++i)
    {
        cin >> nr;
        if (a.find(nr) == a.end() && b.find(nr) == b.end())
        {
            a.emplace(nr);
        }
        else if (b.find(nr) == b.end())
        {
            a.erase(nr);
            b.emplace(nr);
        }
    }

    cout << *min_element(a.begin(), a.end());
}



// ID: #2628.