#include <fstream>
#include <cmath>
#include <bitset>
using namespace std;
const int MAX_NR = 1e7 - 1;
bitset<MAX_NR + 1> is_prime;


void Eratosthenes()
{
    is_prime[0] = is_prime[1] = 1;
    
    for (int j = 4; j <= MAX_NR; j += 2)
    {
        is_prime[j] = 1;
    }

    for (int i = 3; i * i <= MAX_NR; i += 2)
    {
        if (is_prime[i] == 0)
        {
            for (int j = i * i; j <= MAX_NR; j += i)
            {
                is_prime[j] = 1;
            }
        }
    }
}


bool has_nr_divs_prime(int &nr)
{
    int nr_divs = 1, cur_exp = 0;
    if (nr % 2 == 0)
    {
        while (nr % 2 == 0)
        {
            nr /= 2;
            ++cur_exp;
        }
        nr_divs *= (cur_exp + 1);
        cur_exp = 0;
    }

    for (int fac = 3; fac * fac <= nr; fac += 2)
    {
        if (nr % fac == 0)
        {
            while (nr % fac == 0)
            {
                nr /= fac;
                ++cur_exp;
            }
            nr_divs *= (cur_exp + 1);
            cur_exp = 0;
        }
    }

    if (nr > 1)
    {
        nr_divs *= 2;
    }

    return is_prime[nr_divs] == 0;
}


int main()
{
    ifstream fin("prim013.in");

    int n;
    fin >> n;

    int res = 0;
    Eratosthenes();
    while (n--)
    {
        int nr;
        fin >> nr;
        
        if (is_prime[nr] == 0)
        {
            ++res;
        }
        else if (sqrt(nr) == floor(sqrt(nr)))
        {
            res += has_nr_divs_prime(nr);
        }
    }

    ofstream fout("prim013.out");

    fout << res;
}


// ID: #2328.