#include <iostream>
#include <cmath>
#include <stack>
using namespace std;
const int MAX_NR_PEGS = 5e1;
stack<int> peg[MAX_NR_PEGS + 1];
int query_answer[MAX_NR_PEGS + 1];


inline bool is_perf_sq(const int &a)
{
    return sqrt(a) == floor(sqrt(a));
}


void precalc_queries()
{
    for (int nr = 1, nr_pegs = 0; ; ++nr)
    {
        bool found_peg = false;
        for (int cur_peg = 1; !found_peg && cur_peg <= nr_pegs; ++cur_peg)
        {
            if (is_perf_sq(peg[cur_peg].top() + nr))
            {
                found_peg = true;
                peg[cur_peg].emplace(nr);
            }
        }
        if (!found_peg)
        {
            query_answer[nr_pegs] = nr - 1;
            if (nr_pegs == 50)
            {
                return;
            }
            peg[++nr_pegs].emplace(nr);
        }
    }
}


int main()
{
    precalc_queries();
    
    cin.sync_with_stdio(0);
    
    int T;
    cin >> T;

    while (T--)
    {
        int N;
        cin >> N;

        cout << query_answer[N] << "\n";
    }
}
