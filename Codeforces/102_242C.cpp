#include <iostream>
#include <queue>
#include <algorithm>
#include <set>
#include <map>
using namespace std;
const int MAX_SIZE = 1e5;
const short dl[] = {-1, -1, 0, 1, 1,  1,  0, -1},
            dc[] = { 0,  1, 1, 1, 0, -1, -1, -1};

// IMPORTANT: can't use unordered_map nor unordered_set since those don't have
// a hash function for pair<int, int>, so you'd have to make one yourself, and
// fuck going through that shit; instead you can use set and map which apparently
// have a hash function for pair<int, int> by default, at the cost in this case
// I guess of O(log n) complexity instead of average O(1).
set<pair<int,int>> ranges;
// Distance from beg position to every other (accessible) one.
map<pair<int,int>, int> dist;
int beg_line, beg_col, end_line, end_col;


void BFS(const int &x, const int &y)
{
    queue<pair<int,int>> q;
    q.push({x, y});
    dist[make_pair(x, y)] = 0;

    while (!q.empty())
    {
        pair<int,int> pos = q.front();
        q.pop();

        for (short i = 0; i < 8; ++i)
        {
            int new_line = pos.first + dl[i];
            int new_col = pos.second + dc[i];

            if (dist[{new_line, new_col}] == -1)
            {
                if (new_line == end_line && new_col == end_col)
                {
                    cout << dist[pos] + 1;
                    exit(0);
                }
                dist[{new_line, new_col}] = dist[pos] + 1;
                q.push({new_line, new_col});
            }
        }
    }
}


int main()
{
    cin.sync_with_stdio(0);

    int n;
    cin >> beg_line >> beg_col >> end_line >> end_col;    
    cin >> n;

    while (n--)
    {
        int line, a, b;
        cin >> line >> a >> b;

        for (int col = a; col <= b; ++col)
        {
            ranges.insert({line, col});
        }
    }

    for (const auto &pos : ranges)
    {
        // Beginning distance is -1 (also kind of a sentinel value), except
        // for beg pos, which we'll set to 0 when beginning BFS.
        dist[{pos.first, pos.second}] = -1;
    }

    BFS(beg_line, beg_col);
    cout << "-1";
}