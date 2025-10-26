#include <fstream>
#include <cctype>
#include <vector>
#include <algorithm>
#include <string>
#include <unordered_map>
using LL = long long;
using namespace std;
const LL MAX_LEN = 1e5;
unordered_map<char, int> coeff_val; 
char seq[MAX_LEN + 1];


int main()
{
    ifstream cin("eq4.in");

    int C;
    cin >> C;

    switch (C)
    {
    case 1:
    {
        cin >> seq;

        string cur_nr;
        int res_nr = 0;
        for (int i = 0; seq[i]; ++i)
        {
            switch (seq[i])
            {
            case 'x':
            case 'y':
            case 'z':
            case 't':
                // Taking care of the case where the current coeff of x, y, z, t is 1 or -1. 
                // 'i' is NEVER 0 if we get to these cases.
                if (!isdigit(seq[i - 1]))
                {
                    res_nr += stoi(cur_nr + "1");
                }
                else
                {
                    res_nr += stoi(cur_nr);
                }
                cur_nr = "";  // Reset.
                break;

            case '-':
            case '+':
                // Check if last character wasn't a letter (and enter this if it wasn't).
                // This is how we add the free term to the resulting sum.
                if (i != 0 && !isalpha(seq[i - 1]))
                {
                    res_nr += stoi(cur_nr);
                    cur_nr = "";  // Reset.
                }

            default:
                cur_nr += seq[i];
            }
        }

        // We enter this only if the last number is a free term, since
        // it is pretty easy to see that if the last number were a coeff,
        // we would have "counted" it already.
        if (cur_nr != "")
        {
            res_nr += stoi(cur_nr);
        }

        ofstream cout("eq4.out");

        cout << res_nr;

        break;
    }

    default:
        cin >> seq;

        string cur_nr;
        int free_term = 0;
        for (int i = 0; seq[i]; ++i)
        {
            switch (seq[i])
            {
            case 'x':
            case 'y':
            case 'z':
            case 't':
                // Taking care of the case where current coeff of x, y, z, t is 1 or -1. 
                // 'i' is NEVER 0 if we get here.
                if (!isdigit(seq[i - 1]))
                {
                    coeff_val[seq[i]] += stoi(cur_nr + "1");
                }
                else
                {
                    coeff_val[seq[i]] += stoi(cur_nr);
                }
                cur_nr = "";  // Reset.
                break;

            case '-':
            case '+':
                // Check if last character wasn't a letter.
                // This is how we add the free term to the resulting sum.
                if (i != 0 && !isalpha(seq[i - 1]))
                {
                    free_term += stoi(cur_nr);
                    cur_nr = "";  // Reset.
                }

            default:
                cur_nr += seq[i];
            }
        }

        // We enter this only if the last number is a free term, since
        // it is pretty easy to see that if the last number were a coeff,
        // we would have got it.
        if (cur_nr != "")
        {
            free_term += stoi(cur_nr);
        }
        
        int a, b;
        LL E;
        cin >> a >> b >> E;

        LL res = 0;
        vector<LL> V;
        for (LL x = a; x <= b; ++x)
        {
            for (LL y = a; y <= b; ++y)
            {
                V.push_back(E - x * coeff_val['x'] - y * coeff_val['y'] - free_term);
            }
        }

        sort(begin(V), end(V));

        for (LL z = a; z <= b; ++z)
        {
            for (LL t = a; t <= b; ++t)
            {
                const LL &val = z * coeff_val['z'] + t * coeff_val['t'];
                const auto &occ_positions = equal_range(begin(V), end(V), val);

                // NOTE: checking that *(occ_pos.first) be equal to val isn't necessary (that means
                // I get 100 points and not do that), so I don't know why it's done here (maybe I didn't
                // read it carefully enough or something, idkK):
                // https://www.geeksforgeeks.org/count-number-of-occurrences-or-frequency-in-a-sorted-array/

                // If 'val' isn't in 'V', then we're just going to add 0 (not hard to see)
                // to 'res', which means nothing will be done really, and honestly I reckon
                // this is faster (in running time) than *also* checking every time if 'val'
                // is in 'V' or not...
                res += occ_positions.second - occ_positions.first;
            }
        }

        ofstream cout("eq4.out");

        cout << res;
    }
}


// ID: #2444.