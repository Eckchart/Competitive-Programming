#include <iostream>
#include <unordered_map>
#include <utility>
using namespace std;
unordered_map<char, bool> can_be_stepped;
short m, n;
pair<short, short> beg_pos, end_pos;
char Graph[15][15];
char direction[][10] = {"forth", "right", "left"};
const short row[] = {-1, 0,  0};
const short col[] = { 0, 1, -1};


inline bool is_in_graph(const short &i, const short &y)
{
    return i >= 1 && i <= m && y >= 1 && y <= n;
}


void precalc()
{
    can_be_stepped['I'] = can_be_stepped['E'] = can_be_stepped['H'] =
    can_be_stepped['O'] = can_be_stepped['V'] = can_be_stepped['A'] = 1;
}


inline bool is_steppable(char c)
{
    return can_be_stepped[c];
}


void DFS(short x, short y)
{
    for (short i = 0; i < 3; ++i)
    {
        short new_x = x + row[i];
        short new_y = y + col[i];
        if (is_in_graph(new_x, new_y))
        {
            if (Graph[new_x][new_y] == '1')
            {
                Graph[new_x][new_y] = '0';
                cout << direction[i] << " ";
                DFS(new_x, new_y);
            }

            else if (new_x == end_pos.first && new_y == end_pos.second)
            {
                cout << direction[i] << "\n";
                return;
            }
        }
    }
}


int main()
{
    precalc();
    ios::sync_with_stdio(0);
    cin.tie(0);

    short t;
    cin >> t;
    while (t--)
    {
        cin >> m >> n;
        for (short i = 1; i <= m; ++i)
        {
            for (short j = 1; j <= n; ++j)
            {
                cin >> Graph[i][j];
                if (Graph[i][j] == '@')
                {
                    beg_pos = {i, j};
                }
                else if (Graph[i][j] == '#')
                {
                    end_pos = {i, j};
                }
                else if (is_steppable(Graph[i][j]))
                {
                    Graph[i][j] = '1';
                }
                else
                {
                    Graph[i][j] = '0';
                }
            }
        }

        DFS(beg_pos.first, beg_pos.second);
    }
}