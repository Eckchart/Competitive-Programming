#include <fstream>
#include <vector>
using namespace std;
const int M = 1e6;
vector<int> res;


int main()
{
    ifstream fin("suml.in");

    int N, P;
    fin >> N >> P;
    res.resize(N + 1);

    long long cur_seq_nr = P;
    int cur_col_nr = 1, cur_line = N;
    for (int i = 1; i <= N * N; ++i)
    {
        if (cur_col_nr <= cur_line)
        {
            res[cur_line] += cur_seq_nr;
        }
        else
        {
            res[cur_col_nr] += cur_seq_nr;
        }
        
        // i.e., this'll only have values in the interval [1, N].
        cur_col_nr = cur_col_nr % N + 1;
        cur_seq_nr = (cur_seq_nr * cur_seq_nr + 1) % M;
        cur_line = N - i / N;
    }

    ofstream fout("suml.out");
    for (int i = 1; i <= N; ++i)
    {
        fout << res[i] << " ";
    }
}


// done
