#include <iostream>
using namespace std;
using ULL = unsigned long long;
using LL = long long;
using pii = pair<int, int>;
const int MAX_N = 1e7;
int nr_divisors[MAX_N + 1];


int main()
{
    cin.sync_with_stdio(0);

    int N;
    cin >> N;

    for (int i = 1; i <= N; ++i)
    {
        for (int j = i; j <= N; j += i)
        {
            ++nr_divisors[j];
        }
    }

    LL res = 0;
    for (int K = 1; K <= N; ++K)
    {
        res += (LL)K * nr_divisors[K];
    }

    cout << res;
}
