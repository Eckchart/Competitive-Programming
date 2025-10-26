#include <fstream>
#include <unordered_map>
using namespace std;
using US = unsigned short;
using UL = unsigned;
US m, n, res, nr, i, j;
UL p, fac;
unordered_map<UL, UL> prime_facs_p, prime_facs_col_prod[300];
bool ok = 1;


void get_prime_facs(US nr, US &col)
{
    while (nr % 2 == 0)
    {
        ++prime_facs_col_prod[col][2];
        nr /= 2;
    }

    for (fac = 3; fac * fac <= nr; fac += 2)
    {
        while (nr % fac == 0)
        {
            ++prime_facs_col_prod[col][fac];
            nr /= fac;
        }
    }

    if (nr > 1)
    {
        ++prime_facs_col_prod[col][nr];
    }
}


void get_prime_facs_p()
{
    while (p % 2 == 0)
    {
        ++prime_facs_p[2];
        p /= 2;
    }

    for (fac = 3; fac * fac <= p; fac += 2)
    {
        while (p % fac == 0)
        {
            ++prime_facs_p[fac];
            p /= fac;
        }
    }

    if (p > 1)
    {
        ++prime_facs_p[p];
    }
}


int main()
{
    ifstream fin("memory003.in");
    
    fin >> m >> n >> p;

    get_prime_facs_p();

    for (i = 0; i < m; ++i)
    {
        for (j = 0; j < n; ++j)
        {
            fin >> nr;
            get_prime_facs(nr, j);
        }
    }

    for (j = 0; j < n; ++j, ok = 1)
    {
        for (const pair<UL, UL> &elem : prime_facs_p)
        {
            if (prime_facs_col_prod[j][elem.first] < elem.second)
            {
                ok = 0;
                break;
            }
        }
        
        res += ok;
    }

    ofstream fout("memory003.out");
    fout << res;
}


// ID: #1450.