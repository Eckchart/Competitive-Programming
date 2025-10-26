#include <fstream>
#include <algorithm>
#include <stack>
#include <vector>
using namespace std;
using LL = long long;
const int M = 1e9 + 7;
const int MAX_SIZE = 1e5;


inline LL my_mod(const LL a, const int mod = M)
{
    return a % mod;
}


int main()
{
    ifstream fin("leftmax.in");

    int N;
    fin >> N;

    vector<int> heights;
    vector<LL> left_bound(MAX_SIZE), right_bound(MAX_SIZE);
    stack<int> elems;
    for (int i = 0; i < N; ++i)
    {
        int height;
        fin >> height;

        heights.emplace_back(height);
        if (elems.empty())
        {
            // Don't need to do 'left_bound[i] = 0' here (normally that would be
            // the logic), since the vector 'left_bound' is already initialised with 0!
            elems.emplace(i);
        }
        else
        {
            while (!elems.empty() && height > heights[elems.top()])
            {
                right_bound[elems.top()] = i - 1;
                elems.pop();
            }
            // Don't need to do 'left_bound[i] = 0' if 'elems' is empty (normally that would
            // be the logic), since the vector 'left_bound' is already initialised with 0!
            if (!elems.empty())
            {
                left_bound[i] = elems.top() + 1;
            }
            elems.emplace(i);
        }
    }
    while (!elems.empty())
    {
        right_bound[elems.top()] = N - 1;
        elems.pop();
    }

    LL res = 0;
    for (int nr_index = 0; nr_index < N; ++nr_index)
    {
        // Doing this here so we don't traverse the whole array
        // an additional time before this.
        left_bound[nr_index] = max(left_bound[nr_index], 2 * nr_index - right_bound[nr_index]);

        res += my_mod((nr_index - left_bound[nr_index] + 1) * (right_bound[nr_index] + 1 - 2 * nr_index));
        // Apparently '(nr_index - left_bound[nr_index] + 1) * (left_bound[nr_index] + nr_index)' can overflow
        // 32-bit integer (it'll be around 3 billion for test 16, and around 2.8 billion for test 14, who knows
        // what the maximum value can be).
        res += my_mod(((nr_index - left_bound[nr_index] + 1) * (left_bound[nr_index] + nr_index)) / 2);
        res = my_mod(res);
    }

    ofstream fout("leftmax.out");
    fout << res;
}


// ID: #3445.
