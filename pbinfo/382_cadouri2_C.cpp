#include <fstream>
#include <numeric>
#include <unordered_map>
using namespace std;
using LL = long long;
const int M = 1e9 + 7;
unordered_map<int, int> exps;


LL bin_op(const LL &a, const pair<int, int> &b)
{
    return (a * (b.second + 1)) % M;
}


void get_prime_exps(LL &nr)
{
    while (nr % 2 == 0)
    {
        nr /= 2;
        ++exps[2];
    }

    for (LL prime_fac = 3; prime_fac * prime_fac <= nr; prime_fac += 2)
    {
        while (nr % prime_fac == 0)
        {
            nr /= prime_fac;
            ++exps[prime_fac];
        }
    }

    if (nr > 1)
    {
        ++exps[nr];
    }
}


int main()
{
    ifstream fin("cadouri2.in");

    short N;
    fin >> N;
    while (N--)
    {
        LL nr;
        fin >> nr;

        get_prime_exps(nr);
    }

    ofstream fout("cadouri2.out");

    // Note: we don't need 'init' to be of type LL (or longer) since
    // we use mod every time which gives a number lower than 10^9 + 7,
    // which does fit in the int type; we still always cast the result
    // to a long long (or higher) in the function (its parameters),
    // since the product (a * (b + 1)) can still overflow the in type!
    fout << accumulate(begin(exps), end(exps), 1, bin_op);
}


// ID: #2342.