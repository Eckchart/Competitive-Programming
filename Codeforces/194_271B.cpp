#include <iostream>
#include <bitset>
#include <algorithm>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
const int MAX_NR = 1e5, MAX_MAT_DIM = 5e2;
bitset<MAX_NR + 1> is_prime = move(bitset<MAX_NR + 1>().set());
int next_prime[MAX_NR + 1];
int sum_col[MAX_MAT_DIM];


void eratosthenes()
{
    is_prime[0] = is_prime[1] = false;
    next_prime[1] = next_prime[2] = 2;

    for (int j = 4; j <= MAX_NR; j += 2)
    {
        is_prime[j] = false;
    }

    int last_prime = 2, nr;
    for (nr = 3; nr * nr <= MAX_NR; nr += 2)
    {
        if (is_prime[nr])
        {
            for (int cur_nr_bet = last_prime + 1; cur_nr_bet <= nr; ++cur_nr_bet)
            {
                next_prime[cur_nr_bet] = nr;
            }
            last_prime = nr;

            for (int mult = nr * nr; mult <= MAX_NR; mult += nr)
            {
                is_prime[mult] = false;
            }
        }
    }

    for (nr += !(nr % 2); nr <= MAX_NR; nr += 2)
    {
        if (is_prime[nr])
        {
            for (int cur_nr_bet = last_prime + 1; cur_nr_bet <= nr; ++cur_nr_bet)
            {
                next_prime[cur_nr_bet] = nr;
            }
            last_prime = nr;
        }
    }

    for (int cur_nr_bet = last_prime + 1; cur_nr_bet <= MAX_NR; ++cur_nr_bet)
    {
        next_prime[cur_nr_bet] = MAX_NR + 3;
    }
}


int main()
{
    eratosthenes();
    
    cin.sync_with_stdio(0);

    int n, m;
    cin >> n >> m;

    int min_line_sum = 5e7;
    for (int line = 0; line < n; ++line)
    {
        int cur_line_sum = 0;
        for (int col = 0; col < m; ++col)
        {
            int nr;
            cin >> nr;

            cur_line_sum += next_prime[nr] - nr;
            sum_col[col] += next_prime[nr] - nr;
        }

        min_line_sum = min(min_line_sum, cur_line_sum);
    }

    cout << min(min_line_sum, *min_element(sum_col, sum_col + m));
}
