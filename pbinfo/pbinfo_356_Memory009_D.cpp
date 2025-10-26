#include <fstream>
#include <iostream>
#include <unordered_map>
using namespace std;
using US = unsigned short;
using UL = unsigned long;
UL n, m, i;
US nr;
unordered_map<US, bool> occ1, occ2;


int main()
{
    ifstream fin("memory009.in");
    fin >> n >> m;
    for (i = 0; i < n; ++i)
    {
        fin >> nr;
        occ1[nr] = 1;
    }
    for (i = 0; i < m; ++i)
    {
        fin >> nr;
        occ2[nr] = 1;
    }

    ofstream fout("memory009.out");
    // doing 'for (const pair<US, bool> &elem : occ1)' stuff doesn't work
    // because the output has to be in ascending order, and since it's
    // an unordered_map, it most likely won't be in an ascending order;
    // it works fine if you iterate like this or just use an std::map.
    for (i = 0; i <= 30; ++i)
    {
        if (occ1[i] && occ2[i])
        {
            fout << i << " ";
        }
    }
}


// ID: #2302.