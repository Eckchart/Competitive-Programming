#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
string mom, dad;
int len_mom, len_dad;


int LCS(const int ind_mom, const int ind_dad, vector<vector<int>> &mem)
{
    if (ind_mom == len_mom || ind_dad == len_dad)
    {
        return 0;
    }

    if (mem[ind_mom][ind_dad] != -1)
    {
        return mem[ind_mom][ind_dad];
    }

    if (mom[ind_mom] == dad[ind_dad])
    {
        return mem[ind_mom][ind_dad] = LCS(ind_mom + 1, ind_dad + 1, mem) + 1;
    }
    else
    {
        return mem[ind_mom][ind_dad] = max(LCS(ind_mom + 1, ind_dad, mem), LCS(ind_mom, ind_dad + 1, mem));
    }
}


int main()
{
    cin.sync_with_stdio(0);

    for (int case_nr = 1; ; ++case_nr)
    {
        getline(cin, mom);
        if (mom.front() == '#')
        {
            return 0;
        }
        getline(cin, dad);
        len_mom = mom.size(), len_dad = dad.size();
        vector<vector<int>> mem(len_mom, vector<int>(len_dad, -1));

        cout << "Case #" << case_nr << ": you can visit at most " << LCS(0, 0, mem) << " cities.\n";
    }
}
