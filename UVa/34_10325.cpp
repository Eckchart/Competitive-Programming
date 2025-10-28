#include <iostream>
#include <vector>
using namespace std;
using ULL = unsigned long long;
using LL = long long;
using pii = pair<int, int>;
vector<int> random_nrs;
int N, M;


LL lcm(LL a, int b)
{
    LL prod = a * b;
    
    while (b)
    {
        int aux = b;
        b = a % b;
        a = aux;
    }

    return prod / a;
}


void inclusion_exclusion()
{
    int nr_div = 0;
    
    for (int i = 1; i < (1 << M); ++i)
    {
        int nr_terms = 0;
        LL res_lcm = 1;
        for (int j = 0; j < M; ++j)
        {
            if ((1 << j) & i)
            {
                ++nr_terms;
                res_lcm = lcm(res_lcm, random_nrs[j]);
            }
        }

        int sign = 1;
        if (nr_terms % 2 == 0)
        {
            sign = -1;
        }

        nr_div += sign * N / res_lcm;
    }

    cout << N - nr_div << "\n";
}


int main()
{
    cin.sync_with_stdio(0);

    while (cin >> N >> M)
    {
        for (int i = 0; i < M; ++i)
        {
            int nr;
            cin >> nr;

            random_nrs.emplace_back(nr);
        }

        inclusion_exclusion();

        random_nrs.clear();
    }
}
