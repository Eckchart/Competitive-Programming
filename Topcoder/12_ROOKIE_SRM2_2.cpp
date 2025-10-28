#include <bits/stdc++.h>
#include <cassert>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pl = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;


class PairedMultiples
{
public:
    int selectedTotal(vector<int> values, int multiple)
    {
        const int nr_elems = values.size();
        vector<bool> is_nice(nr_elems);

        for (int i = 0; i < nr_elems; ++i)
        {
            for (int j = i + 1; j < nr_elems; ++j)
            {
                if ((values[i] + values[j]) % multiple == 0)
                {
                    is_nice[i] = is_nice[j] = true;
                }
            }
        }

        int res{};
        for (int i = 0; i < nr_elems; ++i)
        {
            res += is_nice[i] * values[i];
        }

        return res;
    }
};


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);


}
