#include <fstream>
#include <cmath>
using namespace std;
int nr_pows[10];


inline short get_pow(const int &nr)
{
    return log10(nr);
}


int main()
{
    ifstream fin("puteri6.in");

    int n;
    fin >> n;

    int nr, cnt = 0;

    while (fin >> nr)
    {
        ++nr_pows[get_pow(nr)];
        ++cnt;
    }

    ofstream fout("puteri6.out");
    if (cnt < n)
    {
        fout << "Nu exista";
        return 0;
    }
    
    int cur_pos = 0;
    for (short i = 0; i <= 9; ++i)
    {
        if (cur_pos + nr_pows[i] >= n)
        {
            for (; cur_pos != n; ++cur_pos);

            int res_nr = 1;
            for (short q = 0; q < i; ++q)
            {
                res_nr *= 10;
            }
            fout << res_nr;

            return 0;
        }
        cur_pos += nr_pows[i];
    }
}


// ID: #2843.