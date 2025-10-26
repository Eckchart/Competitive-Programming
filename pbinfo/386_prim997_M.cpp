#include <fstream>
#include <algorithm>
#include <bitset>
using namespace std;
const int SQRT_MAX_NR = 1e7 - 1;
bitset<SQRT_MAX_NR + 1> is_prime;
int S[SQRT_MAX_NR + 1];
int first_max_len_pos[SQRT_MAX_NR + 1];


void eratosthenes()
{
    is_prime[0] = is_prime[1] = 1;
    for (int j = 4; j <= SQRT_MAX_NR; j += 2)
    {
        is_prime[j] = 1;
    }

    for (int i = 3; i * i <= SQRT_MAX_NR; i += 2)
    {
        if (is_prime[i] == 0)
        {
            for (int j = i * i; j <= SQRT_MAX_NR; j += i)
            {
                is_prime[j] = 1;
            }
        }
    }

    int cur_max_len = 0, cur_max_len_pos = 1;
    // P.S.: Also see official solution for how to
    // do this without manually going to the first element
    // of the maximum sequence so far every time.
    for (int i = 1; i <= SQRT_MAX_NR; ++i)
    {
        if (is_prime[i] != 0)
        {
            S[i] = S[i - 1] + is_prime[i];
            if (S[i] > cur_max_len)
            {
                cur_max_len = S[i];
                cur_max_len_pos = i;
            }
        }
        first_max_len_pos[i] = cur_max_len_pos;
    }
}


int main()
{
    eratosthenes();
    ifstream fin("prim997.in");

    int n;
    fin >> n;

    ofstream fout("prim997.out");
    while (n--)
    {
        int k;
        fin >> k;

        int _max_len = S[first_max_len_pos[k]];
        int cur_first_max_len_pos = first_max_len_pos[k];
        for (; S[cur_first_max_len_pos]; --cur_first_max_len_pos);

        fout << cur_first_max_len_pos + 1 << " " << _max_len << "\n";
    }
}


// ID: #2327.