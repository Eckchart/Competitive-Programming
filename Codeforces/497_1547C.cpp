#include "bits/stdc++.h"
#include <cassert>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pll = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;


int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int t;
    cin >> t;

    while (t--)
    {
        int k, n, m;
        cin >> k >> n >> m;

        deque<int> a(n), b(m);
        for (auto &nr : a)
        {
            cin >> nr;
        }
        for (auto &nr : b)
        {
            cin >> nr;
        }

        int cur_nr_lines{k};
        deque<int> res;
        bool have_sol{true};
        for (int i = 0; i < n + m && have_sol; ++i)
        {
            if (!a.empty() && a.front() == 0)
            {
                res.emplace_back(0);
                ++cur_nr_lines;
                a.pop_front();
            }
            else if (!b.empty() && b.front() == 0)
            {
                res.emplace_back(0);
                ++cur_nr_lines;
                b.pop_front();
            }
            else
            {
                if (a.empty())
                {
                    if (b.front() > cur_nr_lines)
                    {
                        have_sol = false;
                    }
                    else
                    {
                        res.emplace_back(b.front());
                        b.pop_front();
                    }   
                }
                else if (b.empty())
                {
                    if (a.front() > cur_nr_lines)
                    {
                        have_sol = false;
                    }
                    else
                    {
                        res.emplace_back(a.front());
                        a.pop_front();
                    }
                }
                else if (a.front() < b.front())
                {
                    if (a.front() > cur_nr_lines)
                    {
                        have_sol = false;
                    }
                    else
                    {
                        res.emplace_back(a.front());
                        a.pop_front();
                    }
                }
                else
                {
                    if (b.front() > cur_nr_lines)
                    {
                        have_sol = false;
                    }
                    else
                    {
                        res.emplace_back(b.front());
                        b.pop_front();
                    }
                }
            }
        }

        if (have_sol)
        {
            for (const auto nr : res)
            {
                cout << nr << " ";
            }
            cout << "\n";
        }
        else
        {
            cout << "-1\n";
        }
    }
}
