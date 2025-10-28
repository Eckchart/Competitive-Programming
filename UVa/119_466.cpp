#include "bits/stdc++.h"
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pi = pair<int, int>;
using pll = pair<ll, ll>;
using pd = pair<double, double>;
using pld = pair<ld, ld>;
// #define LOCAL
#ifdef LOCAL
ifstream cin("input.txt");
ofstream cout("output2.txt");
#endif
#define cin ::cin
#define cout ::cout


vector<string> ROTATE_CLOCKWISE(const vector<string> &MAT)
{
    const int nr_lines = MAT.size(), nr_columns = MAT.front().size();
    vector<string> ROTATED_MAT(nr_columns, string(nr_lines, '?'));
    for (int res_line = 0; res_line < nr_columns; ++res_line)
    {
        for (int res_col = 0; res_col < nr_lines; ++res_col)
        {
            ROTATED_MAT[res_line][res_col] = MAT[nr_lines - 1 - res_col][res_line];
        }
    }
    return ROTATED_MAT;
}


vector<string> REFLECT_VERTICALLY(const vector<string> &MAT)
{
    auto REFLECTED_MAT = MAT;
    reverse(begin(REFLECTED_MAT), end(REFLECTED_MAT));
    return REFLECTED_MAT;
}


int main()
{
    cin.tie(0)->sync_with_stdio(0);

    for (int dim, PATTERN_NR = 1; cin >> dim; ++PATTERN_NR)
    {
        cout << "Pattern " << PATTERN_NR << " was ";

        vector<string> init_sq(dim), trans_sq(dim);
        for (int i = 0; i < dim; ++i)
        {
            cin >> init_sq[i] >> trans_sq[i];
        }
        if (init_sq == trans_sq)
        {
            cout << "preserved.\n";
            continue;
        }
        // Try rotations first.
        auto aux = init_sq;
        bool found_sol{false};
        for (int nr_degs = 90; nr_degs <= 270 && !found_sol; nr_degs += 90)
        {
            aux = ROTATE_CLOCKWISE(aux);
            if (aux == trans_sq)
            {
                found_sol = true;
                cout << "rotated " << nr_degs << " degrees.\n";
            }
        }
        if (found_sol)
        {
            continue;
        }
        // Try vertical reflection.
        aux = REFLECT_VERTICALLY(init_sq);
        if (aux == trans_sq)
        {
            cout << "reflected vertically.\n";
            continue;
        }
        // Try vertical reflection + rotations (combination).
        for (int nr_degs = 90; nr_degs <= 270 && !found_sol; nr_degs += 90)
        {
            aux = ROTATE_CLOCKWISE(aux);
            if (aux == trans_sq)
            {
                found_sol = true;
                cout << "reflected vertically and rotated " << nr_degs << " degrees.\n";
            }
        }
        if (!found_sol)
        {
            cout << "improperly transformed.\n";
        }
        // I guess rotations + vertical reflection is an impossible/invalid transformation...
    }
}
