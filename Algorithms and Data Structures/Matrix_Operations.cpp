#include "bits/stdc++.h"
using namespace std;


template<typename T>
vector<vector<T>> ROTATE_CLOCKWISE(const vector<vector<T>> &MAT)
{
    // The resulting rotated matrix's number of lines will be equal to the
    // input matrix's number of columns, and the resulting rotated matrix's number
    // of columns will be equal to the input matrix's number of lines.
    const int nr_lines = MAT.size(), nr_columns = MAT.front().size();
    vector<vector<T>> ROTATED_MAT(nr_columns, vector<T>(nr_lines));

    for (int res_line = 0; res_line < nr_columns; ++res_line)
    {
        for (int res_col = 0; res_col < nr_lines; ++res_col)
        {
            ROTATED_MAT[res_line][res_col] = MAT[nr_lines - 1 - res_col][res_line];
        }
    }

    // 'ROTATED_MAT' will now be your resulting matrix (rotated clockwise (once) from the
    // initial matrix 'MAT').
    return ROTATED_MAT;
}


void REFLECT(const vector<vector<int>> &MAT)
{
    // Obviously the resulting matrix's dimensions will be the same as the
    // input/initial matrix's.
    const int nr_lines = MAT.size(), nr_columns = MAT.front().size();
    vector<vector<int>> REFLECTED_MAT(nr_lines, vector<int>(nr_columns));

    for (int res_line = 0; res_line < nr_lines; ++res_line)
    {
        for (int res_col = 0; res_col < nr_columns; ++res_col)
        {
            REFLECTED_MAT[res_line][res_col] = MAT[res_line][nr_columns - 1 - res_col];
        }
    }

    // 'REFLECTED_MAT' will now be your resulting matrix (reflected about its middle from
    // the initial matrix 'MAT').
}


// Simply adds two matrices (pretty sure the two input matrices need to have identical dimensions
// (identical number of lines and columns)).
void ADD(const vector<vector<int>> &MAT1, const vector<vector<int>> &MAT2)
{
    int nr_lines = MAT1.size(), nr_columns = MAT1.front().size();
    vector<vector<int>> RES_MAT(nr_lines, vector<int>(nr_columns));

    for (int cur_line = 0; cur_line < nr_lines; ++cur_line)
    {
        for (int cur_col = 0; cur_col < nr_columns; ++cur_col)
        {
            RES_MAT[cur_line][cur_col] = MAT1[cur_line][cur_col] + MAT2[cur_line][cur_col];
        }
    }

    // 'RES_MAT' will now be the sum of the two given matrices.
}


// O(n^3) time complexity; there is another algorithm with a better complexity,
// but I'll also write out this one too, I guess.
// BTW, the number of columns of 'MAT1' must be equal to the number of lines of
// 'MAT2' in order for their multiplication to be possible!
void MULTIPLY(const vector<vector<int>> &MAT1, const vector<vector<int>> &MAT2)
{
    // We will further assume that the number of columns of 'MAT1' is equal to
    // the number of lines of 'MAT2'.
    const int nr_lines1 = MAT1.size(), nr_columns1 = MAT1.front().size();
    const int nr_lines2 = MAT2.size(), nr_columns2 = MAT2.front().size();
    // Note: As said above, nr_columns1 = nr_lines2.
    assert(nr_columns1 == nr_lines2);
    
    // Resulting matrix's number of lines will be equal to the number of lines of 'MAT1'
    // (as described above), and its respective number of columns will be equal to the
    // number of columns of 'MAT2' (as described above).
    vector<vector<int>> RES_MAT(nr_lines1, vector<int>(nr_columns2));

    for (int res_line = 0; res_line < nr_lines1; ++res_line)
    {
        for (int res_col = 0; res_col < nr_columns2; ++res_col)
        {
            // Or 'k < nr_lines2'.
            for (int k = 0; k < nr_columns1; ++k)
            {
                RES_MAT[res_line][res_col] += MAT1[res_line][k] * MAT2[k][res_col];
            }
        }
    }

    // 'RES_MAT' will now be the matrix obtained by multiplying 'MAT1' with 'MAT2'.
}
