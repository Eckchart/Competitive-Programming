#include <iostream>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
const int MAX_N = 1e5;
int occ[MAX_N + 1];


int main()
{
    cin.sync_with_stdio(0);

    int N;
    cin >> N;

    LL tot_sum = 0;
    for (int i = 0; i < N; ++i)
    {
        int nr;
        cin >> nr;

        tot_sum += nr;
        ++occ[nr];
    }

    int Q;
    cin >> Q;

    while (Q--)
    {
        int B, C;
        cin >> B >> C;

        tot_sum -= (LL)B * occ[B];
        tot_sum += (LL)C * occ[B];
        occ[C] += occ[B];
        occ[B] = 0;
        cout << tot_sum << "\n";
    }
}
