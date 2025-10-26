#include <iostream>
#include <string>
#include <stack>
#include <queue>
#include <deque>
#include <cassert>
#include <set>
#include <map>
#include <unordered_set>
#include <unordered_map>
#include <numeric>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <vector>
#include <list>
#include <forward_list>
#include <array>
#include <cctype>
#include <cstring>
#include <cmath>
#include <complex>
#include <bitset>
#include <climits>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;


int main()
{
    cin.sync_with_stdio(0);

    int t;
    cin >> t;

    while (t--)
    {
        int n;
        cin >> n;
        string s;
        cin >> s;

        vector<int> subseqs(n), searched[2];
        int last_subseq = 0;
        for (int i = 0; i < n; ++i)
        {
            if (searched[s[i] - '0'].empty())
            {
                subseqs[i] = ++last_subseq;
                searched[(s[i] - '0') ^ 1].emplace_back(last_subseq);
            }
            else
            {
                subseqs[i] = searched[s[i] - '0'].back();
                searched[s[i] - '0'].pop_back();
                searched[(s[i] - '0') ^ 1].emplace_back(subseqs[i]);
            }
        }

        cout << last_subseq << "\n";
        for (const int &subseq : subseqs)
        {
            cout << subseq << " ";
        }
        cout << "\n";
    }
}
