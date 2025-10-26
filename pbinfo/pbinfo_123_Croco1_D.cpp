#include <fstream>
#include <algorithm>
typedef unsigned short US;
const US nr_dirs = 4;
                   // N, E, S,  W.
const short dx[] = { -1, 0, 1,  0 },
            dy[] = {  0, 1, 0, -1 };
US n, m;  // 1 <= n, m <= 100
US cur_nr_crocs = 0, cur_nr_elephs = 0;
US tot_nr_crocs = 0, tot_nr_elephs = 0;
short A[102][102];


void border()
{
    for (US i = 0; i <= n + 1; ++i)
    {
        A[i][0] = A[i][m + 1] = -1;
    }
    for (US j = 0; j <= m + 1; ++j)
    {
        A[0][j] = A[n + 1][j] = -1;
    }
}


void fill(US x, US y, short animal)
{
    for (US i = 0; i < nr_dirs; ++i)
    {
        US new_line = x + dx[i];
        US new_col = y + dy[i];
        
        if (A[new_line][new_col] == 0)
        {
            A[new_line][new_col] = animal;
            if (animal == 2)
            {
                ++cur_nr_crocs;
            }
            else
            {
                ++cur_nr_elephs;
            }
            fill(new_line, new_col, -animal);
        }
    }
}


int main()
{
    std::ifstream fisierIN("croco1.in");
    fisierIN >> n >> m;
    border();
    for (US i = 1; i <= n; ++i)
    {
        for (US j = 1; j <= m; ++j)
        {
            fisierIN >> A[i][j];
        }
    }
    fisierIN.close();

    for (US i = 1; i <= n; ++i)
    {
        for (US j = 1; j <= m; ++j)
        {
            if (A[i][j] == 0)
            {
                A[i][j] = 2;
                // We always increment this by one since we always mark
                // the first value of 0 that we find with 2 (i.e. a crocodile).
                ++cur_nr_crocs;
                fill(i, j, -2);
                tot_nr_crocs += std::max(cur_nr_crocs, cur_nr_elephs);
                tot_nr_elephs += std::min(cur_nr_crocs, cur_nr_elephs);
                // Resetting for the next (possible) use of fill().
                cur_nr_crocs = cur_nr_elephs = 0;
            }
        }
    }

    std::ofstream fisierOUT("croco1.out");
    // No need to use std::max() and std::min() here,
    // since we already used them in the for block above,
    // thus establishing every time we'd exit the fill()
    // function the current total maximum number of
    // crocodiles and elephants (with the crocodiles
    // being as high as possible).
    fisierOUT << tot_nr_crocs << " " << tot_nr_elephs;
    fisierOUT.close();
    return 0;
}


// Note: we need to count separately, every time, the number of crocodiles
// and elephants for an area, and then add them up together to some other
// variables holding account of the final, total number of crocodiles and
// elephants (otherwise, input like
/*
3 7
0 0 0 0 0 0 0
0 1 0 0 0 1 0
1 1 0 0 1 0 1
would give 8 7, instead of 9 6 (what we do is that for all the positions whose
values are 0, *with* the exception of the last 0, we get 8 '-2's and 6 '2's,
so we add the 8 '-2's to the number of crocodiles, accordingly, and the 6 '2's
to the number of elephants; we then encounter one more 0, which is the last in
the matrix (and the last that we encounter, since we'd already gone through the
others), counting it as another crocodile and adding it to the total number of
crocodiles, and since it was 8 beforehand, now it is 9, the total number of
elephants remaining unchanged; thus, final result/output is 9 6).
*/

// Note2: Maybe you could actually do it without using fill() with this
// idea (maybe modified a bit etc.)? (For example you could go line by
// line and get the current number of crocs & elephs and add them to
// the total number of each accordingly etc., although I quite doubt it...)


// ID: #844.