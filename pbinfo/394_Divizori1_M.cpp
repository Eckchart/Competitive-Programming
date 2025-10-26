#include <fstream>
#include <vector>
using namespace std;
const int SQRT_MAX_NR = 1e5;
vector<int> occ(SQRT_MAX_NR + 1);


void get_divs(const int nr)
{
    short cur_nr_divs = 0;
    static ofstream fout("divizori1.out");

    for (int cur_div = 1; cur_div * cur_div <= nr; ++cur_div)
    {
        if (nr % cur_div == 0)
        {
            if (occ[cur_div] != 0)
            {
                ++cur_nr_divs;
            }
            if (cur_div != nr / cur_div && occ[nr / cur_div] != 0)
            {
                ++cur_nr_divs;
            }
        }
    }

    fout << cur_nr_divs << "\n";
}


int main()
{
    ifstream fin("divizori1.in");

    short N, Q;
    fin >> N >> Q;

    while (N--)
    {
        int div_cand;
        fin >> div_cand;

        ++occ[div_cand];
    }

    while (Q--)
    {
        int nr;
        fin >> nr;

        get_divs(nr);
    }
}


// ID: #1596.