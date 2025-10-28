// Note: Also called Prefix Sums or Cumulative Sums.


int A[3][6];  // initial matrix
int S[101][101];  // partial sums matrix
int n = 2;  // number of lines
int m = 5;  // number of columns
#include <iostream>
using namespace std;


void construct_partial_sums_matrix()
{
    for (unsigned i = 1; i <= n; ++i)
    {
        for (unsigned j = 1; j <= m; ++j)
        {
            cout << "A[" << i << "][" << j << "]: " << A[i][j] << "\n";
            S[i][j] = A[i][j] + S[i - 1][j] + S[i][j - 1] - S[i - 1][j - 1];
            cout << "S[" << i << "][" << j << "]: " << S[i][j] << "\n";
        }
    }
}


// This is how you calculate the value of the area where (is, js) are
// the coordinates for the top-left corner, and (ij, jj) are the coordinates
// for the bottom-right corner.
inline void calculate_area_val(unsigned is, unsigned js, unsigned ij, unsigned jj)
{
    int area_sum;
    area_sum = S[ij][jj] + S[is - 1][js - 1] - S[is - 1][jj] - S[ij][js - 1];
}

int main()
{
    for (short i = 1; i <= n; ++i)
    {
        for (short j = 1; j <= m; ++j)
        {
            cin >> A[i][j];
        }
    }

    construct_partial_sums_matrix();

    cout << "S:\n";
    for (short i = 1; i <= 2; ++i)
    {
        for (short j = 1; j <= 5; ++j)
        {
            cout << S[i][j] << " ";
        }
        cout << "\n";
    }
}

// FOR VECTORS:


int A_v[101] = {1, 1, 0, 0, 1, 0, 1, 0, 1, 1, 1, 0, 1, 0, 1, 1, 1, 0, 1, 0, 1};  // initial vector
int S_v[101];  // partial sums vector
int q = 20;  // number of elements of initial vector.


// Note: S[0] is 0 by default, so we needn't explicitly state that /
// initialise S[0] with 0.
void construct_partial_sums_vector()
{
    for (int i = 1; i <= q; ++i)
    {
        S_v[i] = S_v[i - 1] + A_v[i];
    }
}


// This is how you calculate the sum (stored in seq_sum) of the elements
// of x in the range [i, j] (i.e. also including the indices i, and j).
// If we would instead do 'S[j] - S[i]', we would be calculating the
// sum of the elements in the range (i, j].
inline void calculate_seq_sum(unsigned i, unsigned j)
{
    int seq_sum;
    seq_sum = S_v[j] - S_v[i - 1];
}
