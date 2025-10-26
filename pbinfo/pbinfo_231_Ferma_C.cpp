#include <fstream>
#include <ios>
#include <utility>
#include <stack>
#include <algorithm>
using S = short;
using US = unsigned short;
using UL = unsigned long;
const US nr_dirs = 4;
const S dl[] = {-1, 0, 1, 0},
        dc[] = {0, 1, 0, -1};
US v, m, n;
char A[402][402], final_chr;
UL max1, max2, cur_area, cur_zone_nr;
UL zone[402][402], zone_area[400 * 400 + 1];
bool vis_zone[400 * 400 + 1];
std::pair<US, US> final_changed_pos;


// We get a stack overflow for the biggest test with task 1 if we use recursion...
// even though it's still is accepted as a correct solution (with 100 points)...
// (Probably because the alloted stack size for the problem (on the site, for the
// judge), is bigger than the stack size my OS allots (which I'm pretty sure is 1MB
// on Windows)).
void Fill(US x, US y)
{
    std::stack<std::pair<US, US>> cells;
    cells.push({x, y});
    ++zone_area[cur_zone_nr];
    zone[x][y] = cur_zone_nr;

    while (!cells.empty())
    {
        std::pair<US, US> pos = cells.top();
        cells.pop();
        
        for (US i = 0; i < nr_dirs; ++i)
        {
            US new_line = pos.first + dl[i];
            US new_col = pos.second + dc[i];

            if (zone[new_line][new_col] == 0 && A[new_line][new_col] == A[x][y])
            {
                ++zone_area[cur_zone_nr];
                zone[new_line][new_col] = cur_zone_nr;
                cells.push({new_line, new_col});
            }
        }
    }
}


int main()
{
    std::ios_base::sync_with_stdio(false);
    std::ifstream fisierIN("ferma.in");
    fisierIN.tie(NULL);

INIT_READ:
    fisierIN >> v >> m >> n;
    for (US i = 1; i <= m; ++i)
    {
        fisierIN >> (A[i] + 1);
    }
    
FIRST_TASK:
    for (US i = 1; i <= m; ++i)
    {
        for (US j = 1; j <= n; ++j)
        {
            if (zone[i][j] == 0)
            {
                ++cur_zone_nr;
                Fill(i, j);
                max1 = std::max(max1, zone_area[cur_zone_nr]);
            }
        }
    }
    
    if (v == 1)
    {
        std::ofstream fisierOUT("ferma.out");
        fisierOUT.tie(NULL);
        
        fisierOUT << max1;
    }

    else
    {
        for (US i = 1; i <= m; ++i)
        {
            for (US j = 1; j <= n; ++j)
            {
                for (US k = 0; k < nr_dirs; ++k)
                {
                    US new_line1 = i + dl[k];
                    US new_col1 = j + dc[k];
                    char cur_letter = A[new_line1][new_col1];
                    // begin current area value with the area of the initial (first) chosen zone.
                    cur_area = zone_area[zone[new_line1][new_col1]];
                    vis_zone[zone[new_line1][new_col1]] = 1;

                    for (US q = 0; q < nr_dirs; ++q)
                    {
                        US new_line2 = i + dl[q];
                        US new_col2 = j + dc[q];

                        if (vis_zone[zone[new_line2][new_col2]] == 0 &&
                            A[new_line2][new_col2] == cur_letter)
                        {
                            vis_zone[zone[new_line2][new_col2]] = 1;
                            cur_area += zone_area[zone[new_line2][new_col2]];
                        }
                    }

                    // first condition translates to: if the current cell, which was
                    // to be transformed into another one of a different type/letter,
                    // *is already* the letter we want to transform it into, then
                    // we won't be adding 1 to cur_area, since we've already taken
                    // this cell into account (i.e. counted it), so it wouldn't
                    // be right to add 1 more to it. We obviously do do that if the
                    // current cell is not the letter we want to transform it into.
                    // Therefore, it is not hard to see that, if the current cell
                    // is already the letter we wanted to transform it into, we
                    // just don't take this current cell into account at all, since
                    // we will find a cell that is a neighbour of some parcel, and
                    // thus which will be 1 more than if that cell were "inside",
                    // or part of, the parcel.
                    if (vis_zone[zone[i][j]] == 0 && ++cur_area > max2)
                    {
                        max2 = cur_area;
                        final_changed_pos = {i, j};
                        final_chr = cur_letter;
                    }

                RESET:
                    for (US q = 0; q < nr_dirs; ++q)
                    {
                        US new_line = i + dl[q];
                        US new_col = j + dc[q];

                        vis_zone[zone[new_line][new_col]] = 0;
                    }
                }
            }
        }

        std::ofstream fisierOUT("ferma.out");
        fisierOUT.tie(NULL);

        fisierOUT << final_changed_pos.first << " " << final_changed_pos.second << "\n";
        fisierOUT << final_chr;
    }
}


// prety fuCked.


// ID: #1028.