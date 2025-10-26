#include <fstream>
using namespace std;
using L = long;
using UL = unsigned long;
using ULL = unsigned long long;
const UL M = 666013;
UL n, i, nr;
ULL res, base;
bool has_odd;


ULL mod_exp(UL b)
{
    res = 1;
    base = 2;
    while (b)
    {
        if (b & 1)
        {
            res = (res * base) % M;
        }
        base = (base * base) % M;
        b >>= 1;
    }
    return res;
}


int main()
{
    ifstream fin("memory005.in");

    fin >> n;
    for (i = 0; i < n; ++i)
    {
        fin >> nr;
        if (nr % 2)
        {
            has_odd = true;
        }
    }
    
    ofstream fout("memory005.out");
    if (has_odd)
    {
        fout << mod_exp(n - 1) - 1;
    }
    else
    {
        fout << mod_exp(n) - 1;
    }
}


// ID: #1834.