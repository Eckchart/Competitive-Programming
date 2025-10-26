#include <fstream>
#include <cstring>
#include <algorithm>
using namespace std;
using S = short;
using US = unsigned short;
using UL = unsigned long;
US m, n, nr, i, j, k;
US max_seq_len[1000], beg_seq_len[1001], end_seq_len[1000];
S beg[1000];
UL max_len, cur_len;


bool is_prime(US a)
{
    if (a == 2 || a == 3)
    {
        return true;
    }
    if (a % 2 == 0 || a % 3 == 0 || a < 2)
    {
        return false;
    }

    for (k = 5; k * k <= a; k += 6)
    {
        if (a % k == 0 || a % (k + 2) == 0)
        {
            return false;
        }
    }
    return true;
}


int main()
{
    ifstream fin("memory004.in");

    fin >> m >> n;

    memset(beg, -1, n * sizeof(S));

    for (i = 0; i < m - 1; ++i)
    {
        for (j = 0; j < n; ++j)
        {
            fin >> nr;

            if (is_prime(nr))
            {
                if (beg[j] == -1)
                {
                    beg_seq_len[j] = i - beg[j];
                }
                max_seq_len[j] = max(max_seq_len[j], US(i - beg[j]));
            }
            else
            {
                beg[j] = i;
            }
        }
    }

    // i is m - 1 here, i.e. the last line.
    for (j = 0; j < n; ++j)
    {
        fin >> nr;
        if (is_prime(nr))
        {
            end_seq_len[j] = m - 1 - beg[j];
            max_seq_len[j] = max(max_seq_len[j], US(m - 1 - beg[j]));
            if (beg[j] == -1)
            {
                beg_seq_len[j] = m - 1 - beg[j];
            }
        }
    }

    // get the maximum of an individual column.
    max_len = *max_element(max_seq_len, max_seq_len + n);
    // get the maximum (and update every time) of multiple columns,
    // if such a sequence exists.
    cur_len = end_seq_len[0];
    // it's <= because if we have a sequence that, say, goes from
    // column 3 all the way to the last column, then it won't
    // stop at j = n - 1, but it will at j = n because beg_seq_len[n] will
    // be 0 (it is initialised by default), and no other part of the program
    // meddles with that position.
    // Otherwise we'd have to do 'fout << max(max_Len, cur_len)', so yeah
    // whatever you prefer, although it doesn't hurt to do things differently
    // once in a while.
    for (j = 1; j <= n; ++j)
    {
        if (beg_seq_len[j] == m)
        {
            cur_len += m;
        }
        else
        {
            cur_len += beg_seq_len[j];
            max_len = max(max_len, cur_len);
            cur_len = end_seq_len[j];
        }
    }

    ofstream fout("memory004.out");
    fout << max_len;
}


// ID: #1495.