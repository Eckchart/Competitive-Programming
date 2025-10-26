#include <fstream>
#include <unordered_set>
#include <unordered_map>
using namespace std;
using US = unsigned short;
using UL = unsigned long;
const UL M = 180;
UL N, P, Z;
UL res;
unordered_map<US, UL> nr_speed, occ;
unordered_set<US> V;


int main()
{
    ifstream cin("alinieri.in");

    cin >> N >> P >> Z;

    V.reserve(4 * M);
    V.max_load_factor(0.25);
    nr_speed.reserve(4 * M);
    nr_speed.max_load_factor(0.25);
    occ.reserve(4 * M);
    occ.max_load_factor(0.25);

    for (UL i = 0, nr; i < N; ++i)
    {
        cin >> nr;
        V.emplace(nr % M);
        ++nr_speed[nr % M];
    }

    for (UL i = 1; i <= M; ++i)
    {
        for (const UL &cur_speed : V)
        {
            occ[(i * cur_speed) % M] += nr_speed[cur_speed];
        }
        for (UL j = 0; j < M; ++j)
        {
            if (occ[j] >= P)
            {
                res += Z / M;
            }
        }
        occ.clear();
    }
    for (UL i = 1; i <= Z % M; ++i)
    {
        for (const UL &cur_speed : V)
        {
            occ[(i * cur_speed) % M] += nr_speed[cur_speed];
        }
        for (UL j = 0; j < M; ++j)
        {
            if (occ[j] >= P)
            {
                ++res;
            }
        }
        occ.clear();
    }

    ofstream cout("alinieri.out");
    cout << res;
}


// Note: you *do* actually get a TLE (time limit (exceeded)) if you
// don't group planets whose speeds are identical (if taken) modulo N.

// Note2: the difference between one nested 'for' (i.e. one 'for' in a 'for'),
// and two nested 'for's (i.e. two 'for's in a single 'for') (which is what *this*
// program has) isn't really that noticeable/big. 


// ID: #3443.