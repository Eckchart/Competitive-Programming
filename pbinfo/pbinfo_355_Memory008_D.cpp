#include <fstream>
using namespace std;
using UL = unsigned long;
using ULL = unsigned long long;
UL n, i;
ULL nr, res;


int main()
{
    ifstream fin("memory008.in");
    fin >> n;

    for (i = 0; i < n; ++i)
    {
        fin >> nr;
        res ^= nr;
    }
    
    ofstream fout("memory008.out");
    fout << res;
}


// ID: #2280.
