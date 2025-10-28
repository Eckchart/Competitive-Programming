#include "bits/stdc++.h"
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pll = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;
// #define LOCAL
#ifdef LOCAL
ifstream cin("input.txt");
ofstream cout("output2.txt");
#else
ifstream cin("rufe.in");
ofstream cout("rufe.out");
#endif
#define cin ::cin
#define cout ::cout


int main()
{
    ll N, M, A, B, K;
    cin >> N >> M >> A >> B >> K;

    auto get_triang_nrs_sum = [&](const ll bound) -> ll
    {
        return (bound * (bound + 1)) / 2;
    };

    auto get_odd_nrs_sum = [&](const ll bound) -> ll
    {
        return bound * bound;
    };

    auto get_tot_nr_pnts = [&](const ll dist) -> ll
    {
        return 4 * get_triang_nrs_sum(dist);
    };

    // Returns the number of valid points at distance 1..dist from the sock (A, B).
    auto solve = [&](const ll dist) -> ll
    {
        ll nr_valid_pnts = get_tot_nr_pnts(dist);

        // INCLUSION-EXCLUSION PRINCIPLE:
        // subsets of size 1:
        {
            // up
            const ll dist_from_border = dist - (A - 1);
            if (dist_from_border >= 0)  // check if there is such a subset at all
            {
                nr_valid_pnts -= get_odd_nrs_sum(dist_from_border);
            }
        }
        {
            // down
            const ll dist_from_border = dist - (N - A);
            if (dist_from_border >= 0)  // check if there is such a subset at all
            {
                nr_valid_pnts -= get_odd_nrs_sum(dist_from_border);
            }
        }
        {
            // left
            const ll dist_from_border = dist - (B - 1);
            if (dist_from_border >= 0)  // check if there is such a subset at all
            {
                nr_valid_pnts -= get_odd_nrs_sum(dist_from_border);
            }
        }
        {
            // right
            const ll dist_from_border = dist - (M - B);
            if (dist_from_border >= 0)  // check if there is such a subset at all
            {
                nr_valid_pnts -= get_odd_nrs_sum(dist_from_border);
            }
        }

        // subsets of size 2:
        {
            // up + right
            const ll beg_int = (A - 1) + (M - B + 1);
            if (dist - beg_int >= 0)  // check if there is such a subset at all
            {
                nr_valid_pnts += get_triang_nrs_sum(dist - beg_int);
            }
        }
        {
            // right + down
            const ll beg_int = (M - B) + (N - A + 1);
            if (dist - beg_int >= 0)  // check if there is such a subset at all
            {
                nr_valid_pnts += get_triang_nrs_sum(dist - beg_int);
            }
        }
        {
            // down + left
            const ll beg_int = (N - A) + B;
            if (dist - beg_int >= 0)  // check if there is such a subset at all
            {
                nr_valid_pnts += get_triang_nrs_sum(dist - beg_int);
            }
        }
        {
            // left + up
            const ll beg_int = (B - 1) + A;
            if (dist - beg_int >= 0)  // check if there is such a subset at all
            {
                nr_valid_pnts += get_triang_nrs_sum(dist - beg_int);
            }
        }
        return nr_valid_pnts;
    };
    
    int left = 1, right = N + M - 2, mid, ans;
    const ll tot_nr_valid_pnts = N * M - 1;
    while (left <= right)
    {
        mid = left + (right - left) / 2;
        if (tot_nr_valid_pnts - solve(mid - 1) >= K)
        {
            ans = mid;
            left = mid + 1;  // incercam un raspuns mai mare
        }
        else
        {
            right = mid - 1;  // incercam un raspuns mai mic
        }
    }
    cout << ans;
}
