#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pl = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;
const int MAX_NR_PNTS = 7e2;


int gcd(int a, int b)
{
    while (b)
    {
        const int aux = b;
        b = a % b;
        a = aux;
    }
    return a;
}


int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int t;
    cin >> t;
    cin.ignore();

    string line;
    getline(cin, line);  // Ignore blank line (need to do this just once, actually).
    while (t--)
    {
        vector<pi> pnts;
        pnts.reserve(MAX_NR_PNTS);
        int nr_pnts{};
        for ( ; getline(cin, line) && !line.empty(); ++nr_pnts)
        {
            int x, y;
            istringstream line_str(line);
            line_str >> x >> y;

            pnts.push_back({x, y});
        }

        int max_ans{};
        for (int i = 0; i < nr_pnts; ++i)
        {
            // 'cur_ans': maximum number points going through a line
            // which contains point 'pnts[i]' as well.
            // 'nr_same_pnts': nr. of points equal to point 'pnts[i]';
            // will need to add it at the end to 'cur_ans' (not hard to
            // see why, and also not hard to see that we can't just do '++cur_ans'
            // instead, when we find a point equal to point 'pnts[i]').
            int cur_ans{}, nr_same_pnts{};
            // 'slope_occ': nr. of occurrences of the slope formed by
            // point 'pnts[i]' and some point 'pnts[j]', 0 <= i <= j < nr_pnts.
            map<pi, int> slope_occ;
            for (int j = i; j < nr_pnts; ++j)
            {
                const auto &pnt1{pnts[i]}, &pnt2{pnts[j]};

                if (pnt1 == pnt2)
                {
                    ++nr_same_pnts;
                }
                else if (pnt1.first == pnt2.first)
                {
                    cur_ans = max(cur_ans, ++slope_occ[{0, 0}]);
                }
                else
                {
                    int num = pnt1.second - pnt2.second, denom = pnt1.first - pnt2.first;
                    // Interestingly, this 'gcd' function does yield -1 for 2 numbers like '-1, -1'
                    // or '1, -1' (*also* **very** important), which is very important since e.g.
                    // -1 / -1 and 1 / 1 are the same slopes, so if it didn't do that, we'd have to
                    // take care of this manually (e.g. Python's builtin 'math.gcd' function *doesn't*
                    // seem to do this..).
                    const int their_gcd = gcd(num, denom);
                    num /= their_gcd, denom /= their_gcd;

                    cur_ans = max(cur_ans, ++slope_occ[{num, denom}]);
                }
            }

            max_ans = max(max_ans, cur_ans + nr_same_pnts);
        }

        cout << max_ans << "\n";
        if (t)
        {
            cout << "\n";
        }
    }
}
