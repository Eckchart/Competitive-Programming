#include <iostream>
#include <string>
#include <unordered_map>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
const int MAX_N = 1e5;
unordered_map<string, int> occ;


int main()
{
    occ.reserve(4 * MAX_N);
    occ.max_load_factor(0.25);
    cin.sync_with_stdio(0);

    int N;
    cin >> N;
    
    while (N--)
    {
        string verdict;
        cin >> verdict;

        ++occ[verdict];
    }

    for (const string &verdict : {"AC", "WA", "TLE", "RE"})
    {
        cout << verdict << " x " << occ[verdict] << "\n";
    }
}
