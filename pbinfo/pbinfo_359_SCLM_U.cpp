#include <fstream>
#include <stack>
#include <algorithm>
#include <vector>
using namespace std;
using US = unsigned short;
using UL = unsigned long;
US n;
vector<UL> nrs;


int main()
{
    ifstream fin("sclm.in");

    fin >> n;
    vector<US> dp(n, 1);
    nrs.reserve(n);
    for (US i = 0; i < n; ++i)
    {
        fin >> nrs[i];
    }

    for (US i = 1; i < n; ++i)
    {
        for (US j = 0; j < i; ++j)
        {
            if (nrs[j] < nrs[i])
            {
                dp[i] = max(dp[i], US(dp[j] + 1));
            }
        }
    }

    ofstream fout("sclm.out");
    US max_len = *max_element(begin(dp), end(dp));
    fout << max_len << "\n";

    stack<UL> LIS;
    for (US i = n - 1, cur_len = max_len; cur_len != 0; --i)
    {
        if (dp[i] == cur_len)
        {
            --cur_len;
            LIS.emplace(i + 1);
        }
    }

    // Displaying the subarray.
    while (!LIS.empty())
    {
        fout << LIS.top() << " ";
        LIS.pop();
    }
}


// ID: #396.