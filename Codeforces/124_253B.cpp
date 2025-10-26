#include <fstream>
#include <vector>
#include <algorithm>
using namespace std;
int n, res = 0;
vector<int> nrs;


int b_search(const int &nr_pos)
{
    int left = nr_pos, right = n - 1, mid;
    int this_res = 0;
    
    while (left <= right)
    {
        mid = (left + right) / 2;

        if (2 * nrs[nr_pos] >= nrs[mid])
        {
            // Try a better, more optimal choice (number).
            // (Yes, 'mid - nr_pos + 1' is > than 'this_res' every
            // time we get here).
            this_res = mid - nr_pos + 1;
            left = mid + 1;
        }
        else
        {
            // Try a lower number, so that perhaps it may be <= than twice
            // of our current number (current number = nrs[nr_pos]).
            right = mid - 1;
        }
    }

    return this_res;
}


int main()
{
    ifstream fin("input.txt");

    fin >> n;

    for (int i = 0; i < n; ++i)
    {
        int nr;
        fin >> nr;

        nrs.emplace_back(nr);
    }

    sort(begin(nrs), end(nrs));

    for (int i = 0; i < n; ++i)
    {
        res = max(res, b_search(i));
    }

    ofstream fout("output.txt");

    fout << n - res;
}