#include <fstream>
#include <utility>
typedef unsigned long UL;
typedef unsigned long long ULL;
/* 1 <= n <= 100.000;
 * 1 <= X <= 1.000.000.000;
 * 1 <= element of array < 1.000.000.
 */
UL n, X;
// beg_val: the position of the minimum value in the S[] (partial sums)
// vector which exceeds X.
UL beg_val, max_single_val = 0, v[100001];
ULL S[100001];
std::pair<UL, UL> final_pos;


UL binary_search(UL end_val, ULL sum_val)
{
    UL beg = 1, end = end_val, mid;
    UL max_pos, max_val = 0;
    while (beg <= end)
    {
        mid = (beg + end) / 2;
        if (sum_val - S[mid] > X)
        {
            beg = mid + 1;
        }
        else
        {
            if (sum_val - S[mid] > max_val)
            {
                max_val = sum_val - S[mid];
                max_pos = mid;
            }
            end = mid - 1;
        }
    }
    return max_pos;
}


void linear_search(UL beg_val, UL max_single_val)
{
    UL max_nr_books = max_single_val;
    for (UL k = beg_val; k <= n; ++k)
    {
        // find, in logarithmic time, first difference which does not exceed X.
        // (i.e. highest difference which does not exceed X, i.e. highest such number).
        UL i = binary_search(k - 1, S[k]);
        if (S[k] - S[i] > max_nr_books)
        {
            max_nr_books = S[k] - S[i];
            final_pos = {i + 1, k};
        }
        // making sure we're getting the left-most (i.e. the minimum
        // lexicographic, as in the problem) position here.
        else if (S[k] - S[i] == max_nr_books)
        {
            if (i + 1 < final_pos.first || k < final_pos.second)
            {
                final_pos = {i + 1, k};
            }
        }
    }
}


int main()
{
    std::ifstream fisierIN("carti2.in");
    fisierIN >> n >> X;
    for (UL i = 1; i <= n; ++i)
    {
        fisierIN >> v[i];
        S[i] = S[i - 1] + v[i];
        if (S[i] <= X && S[i] > max_single_val)
        {
            beg_val = i + 1;
            max_single_val = S[i];
            final_pos = {1, i};
        }
    }
    linear_search(beg_val, max_single_val);

    std::ofstream fisierOUT("carti2.out");
    fisierOUT << final_pos.first << " " << final_pos.second;
}


// Even though it doesn't really explicitly state it in the problem's description,
// the given array *is* already sorted.


// ID: #1248.