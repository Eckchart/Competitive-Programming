#include <fstream>
#include <bitset>
#include <climits>
#include <unordered_map>
#include <algorithm>
#include <vector>
using namespace std;
const short MAX_SIZE = 5e3;


int main()
{
    ifstream fin("cool.in");

    short p, N, K;
    fin >> p >> N >> K;
    vector<short> nrs;

    for (short i = 0; i < N; ++i)
    {
        short nr;
        fin >> nr;
        nrs.emplace_back(nr);
    }

    switch (p)
    {
    case 1:
    {
        short _max = 0, _min = SHRT_MAX;
        unordered_map<short, short> occ;
        
        for (short i = 0; i < K; ++i)
        {
            _min = min(_min, nrs[i]);
            _max = max(_max, nrs[i]);
            ++occ[nrs[i]];
        }

        ofstream fout("cool.out");
        if (_max - _min + 1 == K)
        {
            fout << _max;
        }
        else
        {
            fout << count_if(begin(occ), end(occ), [](const pair<short, short> &elem)
            {
                return elem.second == 1;
            });
        }
        break;
    }

    default:
    {
        bitset<MAX_SIZE> occ;
        short _min = SHRT_MAX, _max = 0, nr_diff_elems = 0;
        short max_len = 0, nr_max_len = 0;
        
        for (short i = 0; i < N; ++i)
        {
            for (short j = i; j < N; ++j)
            {
                // If we have found a duplicate for the current CANDIDATE consecutive sequence,
                // which begins at 'i' and ends at 'j' (inclusive for both), then it is not
                // hard to see that it isn't possible for us to have any consec. sequence anymore,
                // beginning at 'i'. However, we may definitely have a consec. sequence beginning
                // at i + 1, i + 2, etc... e.g. like in sequence 7 7 6.
                // We observe that if a sequence a1, a2, a3, ..., ak has a duplicate in it but *also*
                // a consecutive sequence, then there is some i & j for which ai, ..., aj is composed
                // only of distinct elements and is also a consecutive sequence.
                if (occ[nrs[j]] == 1)
                {
                    break;
                }
                else
                {
                    occ[nrs[j]] = 1;
                    ++nr_diff_elems;
                }
                _min = min(_min, nrs[j]);
                _max = max(_max, nrs[j]);

                if (_max - _min == j - i && nr_diff_elems == j - i + 1)
                {
                    if (j - i + 1 > max_len)
                    {
                        max_len = j - i + 1;
                        nr_max_len = 1;
                    }
                    else if (j - i + 1 == max_len)
                    {
                        ++nr_max_len;
                    }
                }
            }

            // Reset.
            // For some reason, if occ were a vector<bool> and we would have done occ.clear()
            // on it, the values wouldn't have actually been reset to 0 (I guess it kinda does
            // something else, maybe research...).
            // ALso, sources #22966608 (vector<bool>) and #22966606 (bitset) clearly show that
            // bitset is anyway quite way faster than vector<bool> (I reckon since bitset is
            // static and probably other stuff peculiar to it).
            occ.reset();
            _min = SHRT_MAX, _max = 0;
            nr_diff_elems = 0;
        }
        
        ofstream fout("cool.out");
        fout << max_len << "\n" << nr_max_len;
    }
    }
}


// ID: #1027.
