#include <iostream>
#include <algorithm>
#include <vector>
#include <unordered_map>
#include <string>
using namespace std;
using LL = long long;
using ULL = unsigned long long;
using LD = long double;
using pii = pair<int, int>;
using pll = pair<LL, LL>;
const char alph[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";


inline string get_col_str(int nr)
{
    string res;
    while (nr)
    {
        res += alph[--nr % 26];
        nr /= 26;
    }
    reverse(begin(res), end(res));
    return res;
}


void parse_formula(const int &i, int &j, const int &cur_nr_cols, const string &line,
                   vector<vector<vector<string>>> &sheet)
{
    for (++j; line[j - 1] != ' '; ++j)
    {
        static string cur_cell;

        switch(line[j])
        {
        case ' ':
        case '+':
            sheet[i][cur_nr_cols].emplace_back(cur_cell);
            cur_cell = "";
            break;

        default:
            cur_cell += line[j];
        }
    }
}


string calc_pos(const pii &pos, vector<vector<vector<string>>> &sheet,
                unordered_map<string, pii> &cell_pos)
{
    // If the cell 'pos' is *NOT* a formula, but instead either a formula which has already
    // been calculated, either it was a number from the beginning, stop recursion and return
    // the number.
    if (isdigit(sheet[pos.first][pos.second].front().front()))
    {
        return sheet[pos.first][pos.second].front();
    }

    int res_nr = 0;
    for (const string &cell : sheet[pos.first][pos.second])
    {
        res_nr += stoi(calc_pos(cell_pos[cell], sheet, cell_pos));
    }

    sheet[pos.first][pos.second].clear();
    sheet[pos.first][pos.second].emplace_back(to_string(res_nr));
    // We just ignore the return value when the functions returns for the last time
    // (i.e. when the recursion depth is 0 and we're at this point); no errors
    // (seem to) happen, although you do get some warning(s) about it.
    return to_string(res_nr);
}


int main()
{
    cin.sync_with_stdio(0);
    
    int t;
    cin >> t;

    while (t--)
    {
        int n, m;
        cin >> m >> n;
        cin.ignore();

        vector<vector<vector<string>>> sheet(n, vector<vector<string>>(m));
        unordered_map<string, pii> cell_pos;
        cell_pos.reserve(4 * n * m);
        cell_pos.max_load_factor(0.25);

        for (int i = 0; i < n; ++i)
        {
            string line;
            getline(cin, line);
            line += " ";

            int cur_nr_cols = 0, len_line = line.size();
            for (int j = 0; j < len_line; ++j)
            {
                static string res_nr;
                
                switch (line[j])
                {
                case ' ':
                    cell_pos[get_col_str(cur_nr_cols + 1) + to_string(i + 1)] = {i, cur_nr_cols};
                    sheet[i][cur_nr_cols].emplace_back(res_nr);
                    ++cur_nr_cols;
                    res_nr = "";
                    for (; j < len_line && line[j + 1] == ' '; ++j)
                        ;
                    break;
                case '=':
                    cell_pos[get_col_str(cur_nr_cols + 1) + to_string(i + 1)] = {i, cur_nr_cols};
                    parse_formula(i, j, cur_nr_cols, line, sheet);
                    if (j + 1 != len_line)
                    {
                        --j;
                    }
                    for (; j < len_line && line[j + 1] == ' '; ++j)
                        ;
                    ++cur_nr_cols;
                    break;
                
                default:
                    res_nr += line[j];
                }
            }
        }

        for (int i = 0; i < n; ++i)
        {
            for (int j = 0; j < m - 1; ++j)
            {
                if (!isdigit(sheet[i][j].front().front()))
                {
                    calc_pos({i, j}, sheet, cell_pos);
                }
                cout << sheet[i][j].front() << " ";
            }

            if (!isdigit(sheet[i][m - 1].front().front()))
            {
                calc_pos({i, m - 1}, sheet, cell_pos);
            }
            cout << sheet[i][m - 1].front() << "\n";
        }
    }
}
