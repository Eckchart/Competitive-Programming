#include <fstream>
#include <string>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
const LL MAX_NR = 44721359;


inline LL get_range_sum(const LL a, const LL b)
{
    return ((b - a + 1) * (a + b)) / 2;
}


LL get_end_pos(const LL nr)
{
    LL cur_10pow = 1;
    int cur_nr_digits = 1;
    while (cur_10pow * 10 <= nr)
    {
        cur_10pow *= 10;
        ++cur_nr_digits;
    }

    LL res_sum = 0, last = nr;
    while (cur_10pow > 9)
    {
        res_sum += (cur_nr_digits - 1) * get_range_sum(cur_10pow, last);

        last = cur_10pow - 1;
        cur_10pow /= 10;
        --cur_nr_digits;
    }

    return res_sum;
}


pll b_search(const LL k)
{
    // You can't really use 'k' as an upper bound here (for 'right'), because,
    // while it would indeed be a valid upper bound, when trying to calculate
    // 'beg_pos' and 'end_pos', we will encounter overflow issues for values of
    // 'k' large enough (if 'k' = 10^15, the first value of 'mid' will be (10^15 + 1) / 2,
    // and in the calculation of 'beg_pos' (for instance) we will do the operation
    // (mid * (mid + 1)) / 2, which will obviously result in overflow for the value of 'mid'
    // mentioned above).
    // I guess you could choose any sufficiently large upper bound, at least as large as
    // the maximum number (that we need) when 'k' = 10^15 (is maximum), but not so large
    // as to encounter overflow problems.
    // BTW, I have obtained this current upper bound (44.721.359) by finding the number 'n',
    // such that (n * (n + 1)) / 2 < k <= ((n + 1) * (n + 2)) / 2, for the maximum possible
    // 'k' (maximum 'k' is 10^15 in this case).
    // 'left' begins from 0 solely for the case (when) 'k' = 1.
    LL left = 0, right = MAX_NR, mid;
    while (left <= right)
    {
        mid = left + (right - left) / 2;

        const LL beg_pos = (mid * (mid + 1)) / 2 + get_end_pos(mid) + 1;
        const LL end_pos = ((mid + 1) * (mid + 2)) / 2 + get_end_pos(mid + 1);

        if (beg_pos <= k && k <= end_pos)
        {
            return {mid + 1, beg_pos};
        }

        if (beg_pos < k)
        {
            left = mid + 1;
        }
        else
        {
            right = mid - 1;
        }
    }
}


int main()
{
    ifstream cin("superstring.in");
    ofstream cout("superstring.out");

    int T;
    cin >> T;

    while (T--)
    {
        LL k;
        cin >> k;

        const pll res = b_search(k);
        string nr = to_string(res.first);
        int nr_digits = nr.size();

        cout << nr[(k - res.second) % nr_digits] << "\n";
    }
}
