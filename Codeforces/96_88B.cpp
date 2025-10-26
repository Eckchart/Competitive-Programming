#include <iostream>
#include <vector>
#include <bitset>
using namespace std;
const int MAX_TEXT_LEN = 5e5;
char keyboard[30][30];
char text[MAX_TEXT_LEN];
vector<pair<short, short>> shift_pos;
bitset<150> exists, was_visited, have_to_use_other_hand;
vector<vector<pair<int, int>>> key_positions(150);


inline short sq(const short &a)
{
    return a * a;
}


void precalc(const short &n, const short &m, const short &x)
{
    for (short i = 0; i < n; ++i)
    {
        for (short j = 0; j < m; ++j)
        {
            if (keyboard[i][j] != 'S' && !was_visited[keyboard[i][j]])
            {
                bool ok = 0;

                for (const auto &shift : shift_pos)
                {
                    for (const auto &key_pos : key_positions[keyboard[i][j]])
                    {
                        if (sq(shift.first - key_pos.first) + sq(shift.second - key_pos.second) <= sq(x))
                        {
                            ok = 1;
                            break;
                        }
                    }

                    if (ok)
                    {
                        break;
                    }
                }

                have_to_use_other_hand[keyboard[i][j]] = !ok;
                was_visited[keyboard[i][j]] = true;
            }
        }
    }
}


int main()
{
    cin.sync_with_stdio(0);

    short n, m, x;
    cin >> n >> m >> x;

    for (short i = 0; i < n; ++i)
    {
        for (short j = 0; j < m; ++j)
        {
            cin >> keyboard[i][j];

            exists[keyboard[i][j]] = true;
            key_positions[keyboard[i][j]].push_back({i + 1, j + 1});

            if (keyboard[i][j] == 'S')
            {
                shift_pos.push_back({i + 1, j + 1});
            }
        }
    }

    precalc(n, m, x);

    int q, nr_other_hand = 0;
    cin >> q >> text;

    for (int i = 0; i < q; ++i)
    {
        if ('A' <= text[i] && text[i] <= 'Z')
        {
            if (shift_pos.empty() || !exists[text[i] + ' '])
            {
                cout << "-1";
                return 0;
            }
            else
            {
                nr_other_hand += have_to_use_other_hand[text[i] + ' '];
            }
        }
        else if (!exists[text[i]])
        {
            cout << "-1";
            return 0;
        }
    }

    cout << nr_other_hand;
}