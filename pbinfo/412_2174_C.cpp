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
ifstream cin("numar6.in");
ofstream cout("numar6.out");
#endif
#define cin ::cin
#define cout ::cout
int n, m;
vector<int> a, inters;


void gen_comb(const int last_idx, const int n, const int k)
{
    static ll cur_prod{1};
    static bool to_add;
    if (last_idx == -1)
    {
        to_add = k & 1;
    }
    if (k == 0)
    {
            /* assert(cur_prod <= a[0] * m); */
        inters.emplace_back(to_add ? cur_prod : -cur_prod);
        return;
    }
    for (int i = last_idx + 1; i < n; ++i)
    {
        if ((cur_prod *= a[i]) > a[0] * m)
        {
            cur_prod /= a[i];
            return;
        }
        gen_comb(i, n, k - 1);
        cur_prod /= a[i];
    }
}


int main()
{
    cin >> n >> m;
    a.resize(n);
    for (auto &nr : a)
    {
        cin >> nr;
    }
    int max_subset_size{};
    for (ll cur_prod{1}; cur_prod <= a[0] * m; ++max_subset_size)
    {
        cur_prod *= a[max_subset_size];
    }
    for (int cur_subset_size = 1; cur_subset_size <= max_subset_size; ++cur_subset_size)
    {
        gen_comb(-1, n, cur_subset_size);
    }
    int left = a[0], right = a[0] * m, mid;
    while (left <= right)
    {
        mid = (left + right) / 2;
        int cnt{};
        for (const int inter : inters)
        {
            if (inter < 0)
            {
                cnt -= mid / -inter;
            }
            else
            {
                cnt += mid / inter;
            }
        }
        if (cnt == m)
        {
            int min_decrements(2e9);
            for (const int nr : a)
            {
                min_decrements = min(min_decrements, mid % nr);
            }
            cout << mid - min_decrements;
            return 0;
        }
        if (cnt < m)
        {
            left = mid + 1;
        }
        else
        {
            right = mid - 1;
        }
    }
}

/*
// REALLYYYY cool Eratosthenes-like solution, which I'm pretty sure is quite faster than the
// binary search + PIE solution. Total complexity: like O(n * log(m) + m).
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
ifstream cin("numar6.in");
ofstream cout("numar6.out");
#endif
#define cin ::cin
#define cout ::cout


int main()
{
    int n, m;
    cin >> n >> m;
    vector<int> a(n);
    for (auto &nr : a)
    {
        cin >> nr;
    }
    const int MAX_ANS = a[0] * m;
    vector<bool> is_mult(MAX_ANS + 1);
    // O(n * log(MAX_ANS)) = O(n * log(m)), I THINK.
    for (const int cur_nr : a)
    {
        for (int cur_mult = cur_nr; cur_mult <= MAX_ANS; cur_mult += cur_nr)
        {
            is_mult[cur_mult] = true;
        }
    }
    for (int nr = 2; nr <= MAX_ANS; ++nr)
    {
        if (is_mult[nr] && --m == 0)
        {
            cout << nr;
            return 0;
        }
    }
}
*/

/*
// Priority queue solution (O(m * log2(n))); both this and the official priority queue solution
// seem much slower than the other ones, and after some time measuring as well I actually
// think that if the tests were stronger, they'd TLE, but I'm leaving my version here anyway
// cuz it's a pretty damn cool solution!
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
ifstream cin("numar6.in");
ofstream cout("numar6.out");
#endif
#define cin ::cin
#define cout ::cout


int main()
{
    int n, m;
    cin >> n >> m;
    struct comp
    {
        inline bool operator()(const pi &e1, const pi &e2)
        {
            return e1.first * e1.second > e2.first * e2.second;
        }
    };
    priority_queue<pi, vector<pi>, comp> nrs;
    for (int nr; n-- && cin >> nr; nrs.emplace(nr, 1))
        ;
    int last_nr = -1;
    for (int i = 0; i < m; ++i)
    {
        const auto min_cur_nr = nrs.top();
        nrs.pop();
        if (last_nr == min_cur_nr.first * min_cur_nr.second)
        {
            --i;
        }
        last_nr = min_cur_nr.first * min_cur_nr.second;
        nrs.emplace(min_cur_nr.first, 1 + min_cur_nr.second);
    }
    cout << last_nr;
}
*/
